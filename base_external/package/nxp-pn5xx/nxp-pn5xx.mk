NXP_PN5XX_VERSION = master
NXP_PN5XX_SITE = $(call github,NXPNFCLinux,nxp-pn5xx,$(NXP_PN5XX_VERSION))
NXP_PN5XX_LICENSE = GPL-2.0

$(eval $(kernel-module))
$(eval $(generic-package))
