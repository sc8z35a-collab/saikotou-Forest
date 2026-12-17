#!/usr/bin/env bash
# Native, dependency-light Android build for Linux x86-64. Run from any directory.
set -euo pipefail
builder="$(realpath "$0")"
cd "$(dirname "$builder")/.."
OUT="${BUILD_DIR:-$PWD/.build/android}"
SDK="${ANDROID_HOME:-${ANDROID_SDK_ROOT:-}}"
NDK="${ANDROID_NDK_HOME:-$SDK/ndk/30.0.16248370}"
BT="${BT:-$SDK/build-tools/37.0.0}"
JAR="${ANDROID_JAR:-$SDK/platforms/android-37.2/android.jar}"
NDK_BIN="$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin"
mkdir -p "$OUT"/{res,classes,generated,bin}
OUT="$(realpath "$OUT")"
export PATH="${JAVA_HOME:+$JAVA_HOME/bin:}$BT:$PATH"
if [[ ! -x "$NDK_BIN/clang++" || ! -f "$JAR" || ! -x "$BT/aapt2" ]];then
    echo "Set ANDROID_HOME and ANDROID_NDK_HOME (platform 37.2, build tools 37.0.0, NDK r30)." >&2
    exit 1
fi
GLM_ROOT="${GLM_ROOT:-$OUT/glm-1.0.1}"
if [[ ! -r "$GLM_ROOT/glm/glm.hpp" ]];then
    curl -fsSL 'https://codeload.github.com/g-truc/glm/tar.gz/refs/tags/1.0.1' -o "$OUT/glm.tar.gz"
    echo "9f3174561fd26904b23f0db5e560971cbf9b3cbda0b280f04d5c379d03bf234c  $OUT/glm.tar.gz" | sha256sum -c -
    tar xzf "$OUT/glm.tar.gz" -C "$OUT" glm-1.0.1/glm glm-1.0.1/copying.txt
fi
compile() {
    local abi=$1 triple=$2
    local dest="$OUT/lib/$abi" obj="$OUT/objects/$abi"
    mkdir -p "$dest" "$obj"
    local cxx="$NDK_BIN/${triple}37-clang++"
    local objects=()
    for file in native/*.cpp; do
        local target="$obj/$(basename "$file").o"
        objects+=("$target")
        if [[ ! -f "$target" || "$file" -nt "$target" || "$builder" -nt "$target" || -n "$(find native android -name '*.hpp' -newer "$target" -print -quit)" ]];then
            "$cxx" -std=c++17 -fPIC -O3 -mtune=cortex-x4 -mbranch-protection=standard -DNDEBUG -ffunction-sections -fdata-sections -fvisibility=hidden \
                -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wall -Werror=return-type -I"$GLM_ROOT" -c "$file" -o "$target.tmp"
            mv "$target.tmp" "$target"
        fi
    done
    "$cxx" -shared -static-libstdc++ -Wl,-z,max-page-size=16384 -Wl,-z,common-page-size=16384 -Wl,--gc-sections,--icf=safe,--pack-dyn-relocs=android+relr \
        -Wl,-z,relro,-z,now -Wl,--no-undefined -Wl,-soname,libsaikotou.so -Wl,-s "${objects[@]}" \
        -lGLESv3 -landroid -llog -ljnigraphics -laaudio -lz -o "$dest/libsaikotou.so"
    echo "Built $abi"
}
# A previous build can contain synthetic DEX input classes that no longer exist.
find "$OUT/classes" -type f -name '*.class' -delete
aapt2 compile --dir android/res -o "$OUT/res/res.zip"
aapt2 link -I "$JAR" -o "$OUT/base.apk" --manifest android/AndroidManifest.xml \
    -A assets --java "$OUT/generated" -0 webp -0 bin "$OUT/res/res.zip"
javac -encoding UTF-8 -source 8 -target 8 -Xlint:-options -bootclasspath "$JAR:$BT/core-lambda-stubs.jar" -d "$OUT/classes" \
    android/src/jp/saikotou/forest/*.java "$OUT"/generated/jp/saikotou/forest/*.java
# Build Tools 37.0.0 still bundles an early D8 which warns about API 37.
r8="$OUT/r8-9.6.3.jar"
if [[ ! -f "$r8" ]];then
    curl -fsSL https://dl.google.com/dl/android/maven2/com/android/tools/r8/9.6.3/r8-9.6.3.jar -o "$r8.tmp"
    mv "$r8.tmp" "$r8"
fi
echo "1b6a1ae2e088c7821256c71e1e5df7b0d0b1e4ed397bede779bfe116754895ac  $r8" | sha256sum -c -
java -cp "$r8" com.android.tools.r8.D8 --release --min-api 37 --lib "$JAR" --output "$OUT" "$OUT"/classes/jp/saikotou/forest/*.class
compile arm64-v8a aarch64-linux-android
(
  cd "$OUT"
  zip -q -0 base.apk classes.dex lib/arm64-v8a/libsaikotou.so
  zipalign -f -P 16 4 base.apk aligned.apk
)
KEYSTORE="${SAIKOTOU_KEYSTORE:-$OUT/test-key.p12}"
KEYPASS="${SAIKOTOU_PASSWORD_FILE:-$OUT/test-key.pass}"
if [[ -z "${SAIKOTOU_KEYSTORE:-}" && ! -f "$KEYSTORE" ]];then
    umask 077
    openssl rand -hex 24 > "$KEYPASS"
    keytool -genkeypair -keystore "$KEYSTORE" -storetype PKCS12 -alias saikotou -keyalg RSA \
        -keysize 3072 -validity 10000 -dname 'CN=Local Island Test' -storepass:file "$KEYPASS"
fi
APK="$OUT/bin/Saikotou-Forest.apk"
apksigner sign --ks "$KEYSTORE" --ks-pass "file:$KEYPASS" --v4-signing-enabled false --out "$APK" "$OUT/aligned.apk"
apksigner verify --verbose --print-certs "$APK"
zipalign -c -P 16 4 "$APK"
python3 tools/check_apk.py "$APK" --ndk "$NDK"
badging=$(aapt dump badging "$APK")
grep -qx "sdkVersion:'37'" <<<"$badging"
grep -qx "targetSdkVersion:'37'" <<<"$badging"
echo "$badging" | grep -E '^(package:|sdkVersion|targetSdkVersion|native-code|uses-gl-es|launchable-activity)'
sha256sum "$APK"
