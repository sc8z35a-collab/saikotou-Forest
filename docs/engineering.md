# Android 版のビルドと検証

## 動作環境

- Android 8.0（API 26）以上。ターゲットは Android 15（API 35）です。
- arm64-v8a と x86_64 のライブラリを同じ APK に収録しています。32 ビット専用端末にはインストールできません。
- 横画面、マルチタッチ、OpenGL ES 3.0 が必要です。端末の GPU や発熱に応じて描画性能は異なります。
- サウンドは AAudio で合成します。ネットワークや外部ストレージのアクセス権限は要求しません。

Android 9 の x86_64 エミュレーターで起動とタッチ操作を確認しています。ARM64 版はビルド、署名、パッケージ構成と ELF アラインメントを検査しています。実機でのフレームレート、消費電力、長時間プレイ時の発熱は未測定です。

README の「Android エミュレーター上での操作画面」はエミュレーターから取得したものです。ほかの画像と動画は同じゲームの C++ コード、シェーダーと素材を Linux のオフスクリーン描画に使い、描画品質を高に固定しています。動画のフレームレートは収録用に設定した値です。

## 新規ビルド

Linux x86_64 上で Bash、JDK 17 または 21、Python 3、curl、tar、OpenSSL、zip と Android SDK を用意します。SDK の構成は Platform 35、Build Tools 35.0.0、NDK 27.2.12479018 です。テスト端末を操作する場合は Platform Tools も使います。

```bash
git clone --branch codex/island-survival --single-branch https://github.com/sc8z35a-collab/saikotou-Forest.git
cd saikotou-Forest
export ANDROID_HOME=/path/to/android-sdk
export ANDROID_NDK_HOME="$ANDROID_HOME/ndk/27.2.12479018"
tools/build-android.sh
```

生成物は `.build/android/bin/Saikotou-Forest.apk` に出力されます。素材はすでに `assets/` にあるので元の ZIP は不要です。GLM 1.0.1 は初回に SHA-256 を照合してダウンロードします。手元にある場合は `GLM_ROOT` を `glm/glm.hpp` が見えるディレクトリに設定します。プラットフォームやツールの配置が標準と異なる場合、`ANDROID_JAR` と `BT` でパスを指定できます。

初回はローカルテスト用の署名鍵を作ります。独自の鍵を使う場合は、リポジトリの外に置いたキーストアとパスワードファイルをそれぞれ `SAIKOTOU_KEYSTORE` と `SAIKOTOU_PASSWORD_FILE` に指定します。パスワードや鍵は共有しないでください。既存のインストールをデータごと更新するには同じ署名鍵が必要です。

## 配布ファイルを検証する

```bash
(cd distribution && sha256sum -c SHA256SUMS)
apk=distribution/Saikotou-Forest.apk
"$ANDROID_HOME/build-tools/35.0.0/apksigner" verify --verbose --print-certs "$apk"
"$ANDROID_HOME/build-tools/35.0.0/zipalign" -c -P 16 4 "$apk"
python3 tools/check_apk.py "$apk"
```

`check_apk.py` は両 ABI の ELF64 ヘッダー、16 KB ページ境界、非圧縮のネイティブライブラリ、ファイルの重複、CRC、ゲーム用アセットの内容を確認します。ローカルの `assets/` と比較するので、配布 APK と同じ版のソースで実行してください。

## ゲームの自動テスト

Linux の C++17 コンパイラ、GLM、EGL、OpenGL ES、Mesa、zlib、libwebp の開発用パッケージが必要です。録画のみ FFmpeg と H.264 エンコーダーを使います。

```bash
export GLM_ROOT="$PWD/.build/android/glm-1.0.1"
tools/test-native.sh
tools/test-native.sh traverse
tools/test-native.sh capture islander grove fronds t22 cabin inside villa upstairs rain window night
WIDTH=1920 HEIGHT=960 FPS=30 tools/test-native.sh record
```

既定の保存先は `.build/native/` です。静止画は `frames/` に、導入部の映像は波音を含む `arrival.mp4` に出力されます。テストは実際のセーブと分けた一時ディレクトリを使います。メモリ検査には `SANITIZE=1` を指定できます。

テスト範囲には海岸線の外接寸法、初回の演出と操作開始、横長の画面比率 4 種、二本指操作、拾得、調理、天候、泳ぎ、建築、休息、セーブの復元と破損検出を含みます。浜から最初の家まではプレイヤーを歩かせて入口の通過を確認します。他の家でも各入口を通り、木造家屋の横の部屋や邸宅の上階へ移動します。

`traverse` は、砂浜から全 6 棟の室内と 9 か所の湧き水までの 15 経路を調べます。各経路の始点から実際の移動と衝突判定を使い、途中で座標を書き換えずに目的地まで歩きます。歩行可能性を切り分けるため、空腹や天候の時間経過は進めません。経路の計算はテスト時だけ行い、ゲーム中に道順は表示しません。

## データと描画

- 地形の水平サンプル間隔は 1 m、高さの刻みは 5 mm です。基準海面より高い格子点の外接寸法が東西 1,000 m、南北 2,800 m です。潮際の見た目は波に応じて動きます。
- 4 棟の高床式木造家屋は床面の外形が 17.6 × 14.0 m、2 棟の石造りの邸宅は 27.88 × 20.94 m の 2 階建てです。柱、壁、開口部、階段、家具の配置を移動判定やカメラに反映しています。
- ヤシには根元から樹冠までの曲線、環状の葉痕、弓なりの葉軸、裂けて垂れ下がる小葉を使っています。遠景の樹木画像は同じモデルから生成します。
- `native/` にゲームと描画処理、`android/` に Activity と Android リソース、`assets/glsl/` に GLSL ES のソースがあります。保存データは端末のアプリ専用領域の `strand.sav` に一時ファイル経由で書き込みます。
- `materials/` に 6 組 46 枚の圧縮済み素材シートと検査表があります。元画像 211,647,603 バイトを 35,646,184 バイトに圧縮しました。重複画像 1 枚も元の構成を保つために数えています。APK に収録するのはゲームで使用するタイルやモデル用画像などです。

```bash
python3 tools/check_materials.py
```

元シートを所有している場合は ImageMagick の WebP 対応版を使って再圧縮できます。追加分は ZIP 内の順序で、1〜5 はファイル名順で番号を付けます。

```bash
python3 tools/compress.py --dest .build/atlases /path/to/テクスチャ{1,2,3,4,5}.zip /path/to/追加テクスチャ.zip
```

素材の出典と利用条件は [credits.txt](../assets/credits.txt) にまとめています。提供された元写真、元 ZIP、秘密鍵は配布物に含めていません。
