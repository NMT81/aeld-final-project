#!/bin/sh

# Validate input arguments
if [ "$#" -lt 2 ]; then
    echo "Usage: $0 <SSID> <PASSWORD> [INTERFACE]"
    exit 1
fi

SSID="$1"
PSK="$2"
IFACE="${3:-wlan0}"
CONF_FILE="/tmp/wpa_supplicant_${IFACE}.conf"

# Load the Broadcom Wi-Fi kernel module if the interface is not yet present
if [ ! -d "/sys/class/net/${IFACE}" ]; then
    echo "Loading brcmfmac kernel module..."
    modprobe brcmfmac feature_disable=0x82000 2>/dev/null

    # Wait up to 5 seconds for the kernel/SDIO bus to create wlan0
    COUNT=0
    while [ ! -d "/sys/class/net/${IFACE}" ] && [ "$COUNT" -lt 10 ]; do
        sleep 0.5
        COUNT=$((COUNT + 1))
    done
fi

# Verify the wireless interface now exists
if [ ! -d "/sys/class/net/${IFACE}" ]; then
    echo "Error: Interface ${IFACE} not found after loading brcmfmac."
    exit 1
fi

# Bring the wireless interface up
ip link set "${IFACE}" up

# Generate persistent wpa_supplicant configuration
cat <<EOF > "${CONF_FILE}"
#ctrl_interface=/var/run/wpa_supplicant
#ap_scan=1

network={
    ssid="${SSID}"
    psk="${PSK}"
    key_mgmt=WPA-PSK
}
EOF

# Stop any existing wpa_supplicant instance
killall wpa_supplicant 2>/dev/null
rm -rf /var/run/wpa_supplicant

# Start wpa_supplicant in the background (-B) using nl80211 driver (-D)
echo "Connecting ${IFACE} to '${SSID}'..."
wpa_supplicant -B -i "${IFACE}" -c "${CONF_FILE}" -D nl80211

# Request an IP address via BusyBox DHCP client
udhcpc -i "${IFACE}" -n -q

if [ $? -eq 0 ]; then
    echo "Connected! IP configuration:"
    ip -4 addr show "${IFACE}" | grep inet
else
    echo "Failed to obtain an IP address."
    exit 1
fi
