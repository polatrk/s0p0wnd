
#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

CURL_DIR="${CURL_DIR:-./client/curl-8.23.0_10-win64-mingw}"

if [[ ! -f "$CURL_DIR/lib/libcurl.a" ]]; then
  printf 'libcurl.a introuvable dans %s/lib\n' "$CURL_DIR" >&2
  exit 1
fi

curl_libs=()
for archive in "$CURL_DIR"/lib/*.a; do
  case "$archive" in *.dll.a) continue ;; esac
  curl_libs+=("$archive")
done

x86_64-w64-mingw32-gcc \
  -DCURL_STATICLIB -I"$CURL_DIR/include" -I./deps/cjson -static-libgcc \
  ./client/main.c ./deps/cjson/cJSON.c -o main.exe \
  -Wl,--start-group "${curl_libs[@]}" -Wl,--end-group \
  -lurlmon -ltaskschd -mwindows -lole32 -loleaut32 -luuid \
  -lws2_32 -lcrypt32 -lbcrypt -lwldap32 -lsecur32 -liphlpapi \
  -Wl,-u,_fstat64,--defsym,fstat64=_fstat64

x86_64-w64-mingw32-gcc ./client/svc_reverse_shell.c -o rev.exe -mconsole -ladvapi32 -lws2_32

# x86_64-w64-mingw32-gcc ./client/main.c -o main.exe -lws2_32 -lole32 -loleaut32 -luuid -ltaskschd -mwindows -lurlmon -lcurl -lcjson