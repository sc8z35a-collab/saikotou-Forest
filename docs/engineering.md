# Android 版のビルドと検証

## 動作環境

- Android 17（API 37）以上。最低 API とターゲット API はどちらも 37 です。
- CPU は arm64-v8a 専用です。Cortex-X4 向けに命令をスケジューリングし、ARM64 の基本命令セットを維持しています。
- 横画面、マルチタッチ、OpenGL ES 3.0 が必要です。端末の GPU や発熱に応じて描画性能は異なります。
- サウンドは AAudio で合成します。ネットワークや外部ストレージのアクセス権限は要求しません。

1.5 の検証範囲は[起動と描画の検証記録](release-1.5.md)にまとめています。以下は旧版の記録です。

初期版は Android 9 の x86_64 エミュレーターで配布 APK を起動し、導入部からの操作、採取、荷物の開閉、ランタンの点灯を確認しました。ホーム画面に戻った後でプロセスを終了し、再起動しても場所、所持品、点灯状態が残ることを確認しています。ARM64 版はビルド、署名、パッケージ構成と ELF アラインメントを検査しています。実機でのフレームレート、消費電力、長時間プレイ時の発熱は未測定です。

![Android 9 で再起動後に荷物を開いた画面。ヤシの実 1 個とランタンの点灯表示が残っている](screens/resume.jpg)

上の画像と README の「Android エミュレーター上での操作画面」はエミュレーターから取得しました。ほかの画像と動画は同じゲームの C++ コード、シェーダーと素材を Linux のオフスクリーン描画に使い、描画品質を高に固定しています。ビルド環境によって低木や葉の細かな配置に違いが出ます。動画の毎秒 30 フレームは収録用に設定した値です。

## 新規ビルド

Linux x86_64 上で Bash、JDK 17 または 21、Python 3、curl、tar、OpenSSL、zip と Android SDK を用意します。SDK の構成は Platform 37.2、Build Tools 37.0.0、NDK 30.0.16248370 です。テスト端末を操作する場合は Platform Tools も使います。

```bash
git clone --branch main --single-branch https://github.com/sc8z35a-collab/saikotou-Forest.git
cd saikotou-Forest
export ANDROID_HOME=/path/to/android-sdk
export ANDROID_NDK_HOME="$ANDROID_HOME/ndk/30.0.16248370"
tools/build-android.sh
```

生成物は `.build/android/bin/Saikotou-Forest.apk` に出力されます。素材はすでに `assets/` にあるので元の ZIP は不要です。GLM 1.0.1 と D8（R8 9.6.3）は初回に SHA-256 を照合してダウンロードします。手元にある場合は `GLM_ROOT` を `glm/glm.hpp` が見えるディレクトリに設定します。プラットフォームやツールの配置が標準と異なる場合、`ANDROID_JAR` と `BT` でパスを指定できます。

初回はローカルテスト用の署名鍵を作ります。独自の鍵を使う場合は、リポジトリの外に置いたキーストアとパスワードファイルをそれぞれ `SAIKOTOU_KEYSTORE` と `SAIKOTOU_PASSWORD_FILE` に指定します。パスワードや鍵は共有しないでください。既存のインストールをデータごと更新するには同じ署名鍵が必要です。

初期配布版の検証では、公開ブランチから新たに取得したソースを同じツールチェーンでビルドし、別の鍵で署名しました。APK を ZIP として展開し、署名ファイル `META-INF/SAIKOTOU.RSA` を除く全 149 項目の内容が配布版とバイト単位で一致することを確認しました。

## 配布ファイルを検証する

```bash
(cd distribution && sha256sum -c SHA256SUMS)
apk=distribution/Saikotou-Forest.apk
"$ANDROID_HOME/build-tools/37.0.0/apksigner" verify --verbose --print-certs "$apk"
"$ANDROID_HOME/build-tools/37.0.0/zipalign" -c -P 16 4 "$apk"
python3 tools/check_apk.py "$apk" --ndk "$ANDROID_NDK_HOME"
```

`check_apk.py` はARM64 の ELF64 ヘッダー、16 KB ページ境界、非圧縮のネイティブライブラリ、ファイルの重複、CRC、ゲーム用アセットの内容を確認します。`--ndk` を指定すると Android 17（API 37）のシステムライブラリに必要な関数があるか、Activity のネイティブメソッドに対応する JNI 関数があるかも検査します。配布 APK と同じ版のソースで実行してください。

## ARM64 の起動テスト

Linux に qemu-user を用意して、上記 APK のビルド直後に `tools/test-android-start.sh` を実行します。実際にリンクした ARM64 オブジェクトを使い、地形と建物の生成、照明データの読込、漂着シーンから操作への切り替え、荷物を開く動作を検査します。ストレージはテスト用に差し替えています。Android の Activity、音声デバイス、GPU はこのテストの対象外です。

## ゲームの自動テスト

Linux の C++17 コンパイラ、GLM、EGL、OpenGL ES、Mesa、zlib、libwebp の開発用パッケージが必要です。録画のみ FFmpeg と H.264 エンコーダーを使います。

```bash
export GLM_ROOT="$PWD/.build/android/glm-1.0.1"
tools/test-native.sh
tools/test-native.sh day
tools/test-native.sh display
tools/test-native.sh traverse
tools/test-native.sh capture islander grove fronds t22 cabin inside villa upstairs rain window night
WIDTH=1920 HEIGHT=960 FPS=30 tools/test-native.sh record
WIDTH=1536 HEIGHT=768 FPS=30 tools/test-native.sh record walk
```

既定の保存先は `.build/native/` です。静止画は `frames/` に、導入部の映像は波音を含む `arrival.mp4` に出力されます。`record walk` では浜から木造家屋に入る様子を `walk.mp4` に記録します。どちらも 24 秒です。テストは実際のセーブと分けた一時ディレクトリを使います。メモリ検査には `SANITIZE=1` を指定できます。

歩行映像にはゲーム本体のタッチ入力処理を使い、テスト用プログラムで左右のドラッグを再現しています。位置、姿勢、カメラの値はゲーム本体が更新します。同じ入力を毎秒 24 回、30 回、60 回の間隔で再現し、室内の同じ地点から 30 cm 以内に収まることを検査します。

テスト範囲には海岸線の外接寸法、初回の演出と操作開始、横長の画面比率 4 種、二本指操作、拾得、調理、天候、泳ぎ、建築、休息、セーブの復元と破損検出を含みます。浜から最初の家まではプレイヤーを歩かせて入口の通過を確認します。他の家でも各入口を通り、木造家屋の横の部屋や邸宅の上階へ移動します。

`day` は漂着から翌朝までのゲーム内 24 時間を進めます。画面上の物をタップして水と食料を確保し、雨と夜を越え、ベッドで休みます。所持品や体調をテストから直接変更せず、ゲームのタッチ入力と時間経過だけで生存を確認します。描画を省いて時計を進めるので、実機での連続稼働時間を測るテストには使えません。

`display` は Mesa の OpenGL ES 3.0 で、3 種類の初期描画品質と 6 種類の画面サイズを組み合わせて検査します。960 × 480 から 2,520 × 1,080 までの画面で、描画解像度の切り替え、画面全体への出力、各区画の明暗差、EGL コンテキスト再作成後の位置を確認します。

`traverse` は、砂浜から全 6 棟の室内と 9 か所の湧き水までの 15 経路を調べます。各経路の始点から実際の移動と衝突判定を使い、途中で座標を書き換えずに目的地まで歩きます。歩行可能性を切り分けるため、空腹や天候の時間経過は進めません。経路の計算はテスト時だけ行い、ゲーム中に道順は表示しません。

さらに 1 回、南の浜から北の家まで、時間・天候・空腹・渇き・体温・疲労の処理を有効にしたまま走破します。浜で拾った水筒とヤシの実を携え、標高 106.5 m の地点を通る約 2,844 m の道のりで、雨に遭いながらも家の中まで到達しました。距離には迂回と高低差が含まれます。

## データと描画

- 地形の水平サンプル間隔は 1 m、高さの刻みは 5 mm です。基準海面より高い格子点の外接寸法が東西 1,000 m、南北 2,800 m です。潮際の見た目は波に応じて動きます。
- 4 棟の高床式木造家屋は床面の外形が 17.6 × 14.0 m、2 棟の石造りの邸宅は 27.88 × 20.94 m の 2 階建てです。柱、壁、開口部、階段、家具の配置を移動判定やカメラに反映しています。
- ヤシには根元から樹冠までの曲線、環状の葉痕、弓なりの葉軸、裂けて垂れ下がる小葉を使っています。島のヤシは 4,528 本で、うち 20 本は家屋、浜、湧き水から見える位置と幹の傾きを個別に決めました。遠景の樹木画像は同じモデルから生成します。
- `native/` にゲームと描画処理、`android/` に Activity と Android リソース、`assets/glsl/` に GLSL ES のソースがあります。保存データは端末のアプリ専用領域の `strand.sav` に一時ファイル経由で書き込みます。
- `materials/` に 6 組 46 枚の圧縮済み素材シートと検査表があります。元画像 211,647,603 バイトを 35,646,184 バイトに圧縮しました。重複画像 1 枚も元の構成を保つために数えています。APK に収録するのはゲームで使用するタイルやモデル用画像などです。

```bash
python3 tools/check_materials.py
```

元の ZIP を所有している場合、次の 1 行目で元画像と圧縮画像の SHA-256 をそれぞれ検査表と照合できます。6 つの ZIP は計 204,862,467 バイトで、圧縮後のシートはその 17.40% です。2 行目は ImageMagick の WebP 対応版を使って別フォルダに再圧縮します。追加分は ZIP 内の順序で、1〜5 はファイル名順で番号を付けます。

```bash
python3 tools/check_materials.py --originals /path/to/テクスチャ{1,2,3,4,5}.zip /path/to/追加テクスチャ.zip
python3 tools/compress.py --dest .build/atlases /path/to/テクスチャ{1,2,3,4,5}.zip /path/to/追加テクスチャ.zip
```

素材の出典と利用条件は [credits.txt](../assets/credits.txt) にまとめています。提供された元写真、元 ZIP、秘密鍵は配布物に含めていません。
