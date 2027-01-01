NFC_APP_VERSION = 1.0
NFC_APP_SITE = $(BR2_EXTERNAL_project_base_PATH)/package/nfc_app/src
NFC_APP_SITE_METHOD = local
NFC_APP_DEPENDENCIES = pn7150-nci

define NFC_APP_BUILD_CMDS
	$(MAKE) $(TARGET_CONFIGURE_OPTS) -C $(@D) all
endef

define NFC_APP_INSTALL_TARGET_CMDS
	$(INSTALL) -m 0755 $(@D)/nfcapp $(TARGET_DIR)/usr/bin
	$(INSTALL) -m 0755 $(@D)/nfcapp-start-stop $(TARGET_DIR)/etc/init.d/S99nfcapp
endef

$(eval $(generic-package))
