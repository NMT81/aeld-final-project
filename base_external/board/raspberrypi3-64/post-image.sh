#!/bin/sh
DTC="${HOST_DIR}/bin/dtc"
DTS="${BR2_EXTERNAL_project_base_PATH}/board/raspberrypi3-64/overlays/nxp-pn5xx.dts"
DTBO="${BINARIES_DIR}/rpi-firmware/overlays/nxp-pn5xx.dtbo"
CONFIG_TXT="${BINARIES_DIR}/rpi-firmware/config.txt"

"${DTC}" -@ -I dts -O dtb -o "${DTBO}" "${DTS}"

grep -q "^dtoverlay=nxp-pn5xx" "${CONFIG_TXT}" || echo "dtoverlay=nxp-pn5xx" >> "${CONFIG_TXT}"

exec board/raspberrypi3-64/post-image.sh "$@"
