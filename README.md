# Saikotou Forest

波打ち際で目を覚ます。振り返ると、砂に乗り上げた舟がある。

[Android 版 1.5 をダウンロード](https://github.com/sc8z35a-collab/saikotou-Forest/raw/refs/heads/main/distribution/Saikotou-Forest.apk)　·　[SHA-256](distribution/SHA256SUMS)

[1.5 の変更点と起動時の対処](docs/release-1.5.md)　·　[1.4 の実装一覧とゲーム画面](docs/release-1.4.md)　·　[地下研究所の設計図](docs/plans/Research-Station.pdf)

[漂着シーン（24 秒）](https://github.com/sc8z35a-collab/saikotou-Forest/raw/refs/heads/main/docs/arrival.mp4)　·　[浜から木造家屋の中へ（24 秒）](https://github.com/sc8z35a-collab/saikotou-Forest/raw/refs/heads/main/docs/walk.mp4)

どちらもゲーム本体を PC で描画した音声付きの映像です。歩行映像では移動と視点操作のタッチ入力を再現しています。

![沖合から見た島](docs/screens/island.jpg)

幅 1 km、南北 2.8 km の島で、漂流者の肩越しに森や海岸を歩く一人用のサバイバルゲームです。行き先やクリア条件は決まっていません。初回はタイトル画面や操作説明を挟まず、海上から始まります。

**Android 17（API 37）以上、ARM64、OpenGL ES 3.0 に対応する端末**で遊べます。横画面の全画面表示で、初回からオフラインで動きます。画面の解像度と端末の負荷に応じて描画の細かさが変わります。

POCO F7 ではゲーム画面を最大 2772 × 1280 で描画し、画面に最大 120 Hz を要求します。実際のフレームレートは処理負荷、発熱、OS 設定で変わります。

旧版を使っている場合はそのまま上書き更新してください。APK を端末に保存して開き、Android のインストール画面に従ってください。配布用に署名した APK です。プレイの状態は端末内に自動保存されます。アンインストールすると記録も消えます。

![浜辺に立つ漂流者とヤシの木](docs/screens/grove.jpg)

<details>
<summary>島の風景をさらに見る</summary>

![葉の間から見上げる空](docs/screens/fronds.jpg)

![木造家屋の手前と屋根の奥のヤシ](docs/screens/islander.jpg)

![高床式の木造家屋に入ったところ](docs/screens/inside.jpg)

![蔦の絡まる石造りの邸宅](docs/screens/villa.jpg)

![2 階の回廊と奥の部屋](docs/screens/loft.jpg)

![海から森へ](docs/screens/landfall.jpg)

![ヤシの葉を葺いた小屋](docs/screens/shelter.jpg)

![日没間近の波打ち際](docs/screens/dusk.jpg)

![Android エミュレーター上での操作画面](docs/screens/android.jpg)

</details>

<details>
<summary>操作と暮らし方を確認する</summary>

- 左側をドラッグして移動します。大きく動かすと走ります。右側をドラッグして視点を動かします。ダブルタップで跳びます。
- 手の届く物や水面をタップします。漂流者の背中をタップするか、画面を動かさずに長押しすると荷物を開けます。荷物の外をタップすると閉じます。
- 持ち物をタップして使います。食べ物や飲み水、ランタンのほか、体調も荷物を開いている間に確認できます。
- 乾いた平地で木材を 2 つ、石を 1 つ使うと火を起こせます。火のそばで貝を調理できます。
- 木材を 4 つ、ヤシの葉を 3 つそろえ、平らな場所で小屋の絵をタップすると、目の前に小屋を建てられます。屋根の下で同じ絵をタップすると、建てた小屋を解体できます。
- 家のベッドや自作の小屋の寝床で休めます。島での 1 日は現実の 46 分 24 秒です。力尽きると荷物や自作の小屋を失い、再び浜辺で目を覚まします。

</details>

[ビルドと検証](docs/engineering.md)　·　[素材とクレジット](assets/credits.txt)　·　[テクスチャ圧縮記録](materials/sizes.csv)
