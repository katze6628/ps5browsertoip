
# ps5-ip-browser — Opens the PS5 browser at a configurable URL.
#
# Usage:
#   make IP=YOUR_SERVER_IP
#       -> http://YOUR_SERVER_IP/
#
#   make IP=YOUR_SERVER_IP PORT=8080
#       -> http://YOUR_SERVER_IP:8080/
#
#   make URL=http://YOUR_SERVER_IP:3000/menu
#       -> Specify a complete URL manually.
#
#   make send PS5_HOST=YOUR_PS5_IP
#       -> Sends the ELF payload to elfldr (port 9021).

IP       ?=
PORT     ?=
PATHPART ?= /
SCHEME   ?= http

ifeq ($(strip $(URL)),)
    ifeq ($(strip $(IP)),)
        URL :=
    else ifeq ($(strip $(PORT)),)
        URL := $(SCHEME)://$(IP)$(PATHPART)
    else
        URL := $(SCHEME)://$(IP):$(PORT)$(PATHPART)
    endif
endif

TITLE_ID ?= IPBR00001
APP_NAME ?= IP Browser

PS5_HOST ?= ps5
PS5_PORT ?= 9021
PS5_PAYLOAD_SDK ?= /opt/ps5-payload-sdk
PYTHON   ?= python3

include $(PS5_PAYLOAD_SDK)/toolchain/prospero.mk

BUILD := build
PARAM := $(BUILD)/param.json
ICON  := $(BUILD)/icon0.png
STAMP := $(BUILD)/.config-$(shell printf '%s|%s|%s' '$(URL)' '$(TITLE_ID)' '$(APP_NAME)' | cksum | cut -d' ' -f1)

CFLAGS  := -Os -Wall -Werror -Wno-unused-function
CFLAGS  += -DTARGET_URL='"$(URL)"' -DTITLE_ID='"$(TITLE_ID)"'
CFLAGS  += -DPARAM_JSON_PATH='"$(PARAM)"' -DICON_PNG_PATH='"$(ICON)"'

LDADD   := -lSceSystemService -lSceUserService -lSceAppInstUtil

ELFS := $(BUILD)/ip-browser.elf $(BUILD)/ip-browser-open-only.elf \
        $(BUILD)/ip-browser-uninstall.elf

.PHONY: all clean send send-open info

all: $(ELFS)
	@echo
	@echo "  Target URL : $(URL)"
	@echo "  Title ID   : $(TITLE_ID)"
	@echo "  Output     : $(ELFS)"

$(STAMP):
	@mkdir -p $(BUILD)
	@rm -f $(BUILD)/.config-*
	@touch $@

$(PARAM) $(ICON) &: tools/gen_assets.py $(STAMP)
	$(PYTHON) tools/gen_assets.py '$(URL)' '$(TITLE_ID)' '$(APP_NAME)' $(BUILD)

# Opens the browser and installs/updates the home screen tile.
$(BUILD)/ip-browser.elf: src/main.c $(PARAM) $(ICON) $(STAMP)
	$(CC) $(CFLAGS) -DINSTALL_TILE=1 -o $@ src/main.c $(LDADD)
	$(STRIP) $@

# Opens the browser without modifying the home screen.
$(BUILD)/ip-browser-open-only.elf: src/main.c $(STAMP)
	$(CC) $(CFLAGS) -DINSTALL_TILE=0 -o $@ src/main.c $(LDADD)
	$(STRIP) $@

# Removes the home screen tile.
$(BUILD)/ip-browser-uninstall.elf: src/main.c $(STAMP)
	$(CC) $(CFLAGS) -DUNINSTALL_ONLY=1 -o $@ src/main.c $(LDADD)
	$(STRIP) $@

send: $(BUILD)/ip-browser.elf
	$(PS5_DEPLOY) -h $(PS5_HOST) -p $(PS5_PORT) $<

send-open: $(BUILD)/ip-browser-open-only.elf
	$(PS5_DEPLOY) -h $(PS5_HOST) -p $(PS5_PORT) $<

info:
	@echo $(URL)

clean:
	rm -rf $(BUILD)
