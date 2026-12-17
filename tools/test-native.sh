#!/usr/bin/env bash
# Run the game core on a surfaceless EGL context, or capture specific views.
set -euo pipefail
cd "$(dirname "$0")/.."
out="${NATIVE_OUT:-$PWD/.build/native}"
mkdir -p "$out"/{obj,frames}
out="$(realpath "$out")"
export EGL_PLATFORM="${EGL_PLATFORM:-surfaceless}"
export LIBGL_ALWAYS_SOFTWARE="${LIBGL_ALWAYS_SOFTWARE:-1}"
export MESA_SHADER_CACHE_DIR="${MESA_SHADER_CACHE_DIR:-$out/shaders}"
cxx="${CXX:-c++}"
flags=(-std=c++17 -O2 -Wall -Wextra -pipe -Inative -Itests)
if [[ -n "${GLM_ROOT:-}" ]];then flags+=(-I"$GLM_ROOT");fi
if [[ -n "${GL_INCLUDES:-}" ]];then flags+=(-I"$GL_INCLUDES");fi
if [[ "${SANITIZE:-0}" == 1 ]];then
    flags+=(-O1 -fsanitize=undefined,address -fno-omit-frame-pointer -g)
fi
key=$(printf '%s\n' "$cxx" "${flags[@]}" | sha256sum | cut -c1-12)
build="$out/obj/$key"
mkdir -p "$build"
objects=()
object() {
    local f="$1" o="$build/$(basename "$1").o"
    local headers=(native)
    if [[ "$f" == tests/* ]]; then headers+=(tests); o="$build/test-$(basename "$f").o"; fi
    if [[ ! -s "$o" || "$f" -nt "$o" || -n "$(find "${headers[@]}" -name '*.hpp' -newer "$o" -print -quit)" ]];then
        "$cxx" "${flags[@]}" -c "$f" -o "$o.tmp"
        mv "$o.tmp" "$o"
    fi
    objects+=("$o")
}
for src in native/*.cpp;do
    [[ "$src" == native/android.cpp ]] || object "$src"
done
linktest() {
    local name="$1"
    local linked=("${objects[@]}")
    object "tests/$name.cpp"
    "$cxx" "${flags[@]}" "${objects[@]}" -lz "${WEBP_LINK:--lwebp}" "${EGL_LINK:--lEGL}" -lGLESv2 -o "$build/$name"
    objects=("${linked[@]}")
}
mode="${1:-test}"
if (( $# )); then shift; fi
case "$mode" in
bake-fleet)
    "$cxx" "${flags[@]}" -O3 tools/bake-fleet.cpp "${objects[@]}" \
        -lz "${WEBP_LINK:--lwebp}" "${EGL_LINK:--lEGL}" -lGLESv2 -o "$build/bake-fleet"
    "$build/bake-fleet" "$@"
    ;;
precincts)
    linktest probes
    "$build/probes" "$out/views.ppm" precincts
    magick "$out/views.ppm" -strip -quality 91 assets/world/precincts.webp
    ;;
bake-lab|bake-transfer|bake-contact)
    # Optional offline dependency, not linked to the Android or game targets.
    extra=()
    if [[ -n "${EMBREE_INCLUDE:-}" ]];then extra+=(-I"$EMBREE_INCLUDE");fi
    bake() {
        local src="$1" file="$2"
        "$cxx" "${flags[@]}" -O3 -fopenmp "${extra[@]}" "tools/$src.cpp" "${objects[@]}" \
            -lz "${WEBP_LINK:--lwebp}" "${EGL_LINK:--lEGL}" -lGLESv2 "${EMBREE_LINK:--lembree4}" -o "$build/$src"
        OMP_NUM_THREADS="${OMP_NUM_THREADS:-2}" "$build/$src" "$out/$file"
        cp "$out/$file" "assets/world/$file"
    }
    if [[ "$mode" != bake-transfer ]];then bake bake-research bounce.bin; fi
    if [[ "$mode" != bake-contact ]];then bake bake-transfer irradiance.bin; fi
    ;;
test)
    python3 tools/check_materials.py
    python3 tools/research_materials.py verify
    python3 tools/modern_materials.py verify
    python3 tools/monitor_pack.py
    linktest gameplay
    "$build/gameplay" "$out"
    linktest capture
    "$build/capture" 960 480 "$out/frames" t2.6 t9 t16.7 t22 inside upstairs villa rain night bag
    ;;
probes)
    linktest probes
    "$build/probes" "$out/probes.ppm"
    magick "$out/probes.ppm" -strip -quality 91 assets/cars/light.webp
    "$build/probes" "$out/marine.ppm" fleet
    magick "$out/marine.ppm" -strip -quality 91 assets/world/marine.webp
    ;;
cars)
    linktest cars
    "$build/cars" "$out"
    ;;
fleet|lab|residences|walker|harbor|estate|tower|atrium)
    linktest "$mode"
    "$build/$mode" "$out"
    ;;
traverse|day|ruins)
    linktest "$mode"
    "$build/$mode"
    ;;
display)
    linktest display
    MESA_GLES_VERSION_OVERRIDE="${MESA_GLES_VERSION_OVERRIDE:-3.0}" "$build/display"
    ;;
capture)
    linktest capture
    "$build/capture" "${WIDTH:-1440}" "${HEIGHT:-720}" "$out/frames" "$@"
    ;;
record)
    linktest record
    video=arrival; seconds=24; limit=(); default_width=1280
    if [[ "${1:-}" == walk ]];then video=walk;fi
    if [[ "${1:-}" == tour ]];then
        video=tour; seconds=84; default_width=1440
        limit=(-maxrate 4300k -bufsize 7700k)
    fi
    width="${WIDTH:-$default_width}"; height="${HEIGHT:-$((width/2))}"; fps="${FPS:-24}"
    frames="${FRAMES:-$((fps * seconds))}"
    "$build/record" "$width" "$height" "$fps" "$frames" "$out/sound.f32" "$@" |
        ffmpeg -v warning -y -f rawvideo -pix_fmt rgba -video_size "${width}x${height}" -framerate "$fps" -i - \
            -vf vflip -c:v libx264 -preset fast -crf 18 "${limit[@]}" -threads 2 -pix_fmt yuv420p "$out/film.mp4"
    ffmpeg -v warning -y -i "$out/film.mp4" -f f32le -ar 48000 -ac 2 -i "$out/sound.f32" \
        -c:v copy -c:a aac -b:a 160k -movflags +faststart -shortest "$out/$video.mp4"
    ;;
*) echo "Usage: tools/test-native.sh [test | harbor | estate | tower | residences | precincts | bake-fleet | bake-lab | probes | cars | fleet | lab | ruins | traverse | day | display | capture SCENE... | record [walk|tour]]" >&2; exit 2;;
esac
