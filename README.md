## Quick information
* **[Overview](../../wiki/Overview)** – Project implementation in detail.
* **[Schedule](../../wiki/Schedule)** – Project schedule in detail.
## Build image
&nbsp; &nbsp; &nbsp; ./build.sh
## Program to SD card
&nbsp; &nbsp; &nbsp; sudo dd if=buildroot/output/images/sdcard.img of=/dev/sdb bs=4M conv=fsync status=progress
## Connect to wifi
&nbsp; &nbsp; &nbsp; user: root
&nbsp; &nbsp; &nbsp; pass: root
&nbsp; &nbsp; &nbsp; connect_ap.sh <SSID> <PASSWORD> 
&nbsp; &nbsp; &nbsp; => note the assigned IP address
## Connect web server
&nbsp; &nbsp; &nbsp; Open web browser, type in assigned IP address
