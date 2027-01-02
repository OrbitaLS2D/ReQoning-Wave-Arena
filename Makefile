# ReQoning Wave Arena — run inside distrobox q3dev:
#   make          # engine + gamecode + pak + install
#   make menus    # repack already-built QVMs into rwapak6-vm.pk3 (no compile)
#   make compat   # build rwapak5-q3compat.pk3 and copy it to $(PREFIX)/baserwa
#   make ded      # dedicated server + gamecode + pak + install reqwa.ded.x64 and runserver.sh

PREFIX      ?= $(HOME)/RWA
ARCH        ?= x86_64
JOBS        ?= $(shell nproc)

ENGINE      := engine
ENGINE_OUT  := $(ENGINE)/build/release-linux-$(ARCH)
QVMDIR      := gamecode/build/linux-qvm

# RWA: game data is in numbered paks (OpenArena-style numbers). Later
# names override earlier ones; rwapak6-vm must sort last so QVMs win.
# rwapak4-maps holds the OpenArena maps and levelshots.
# rwapak5-q3compat holds the clean-room Q3/Q3TA compatibility assets (q3compat/).
# Never name a pak pak0.pk3..pak8.pk3 (FS_CheckIdPaks / no-download rules).
PK3_SCRIPTS := build/rwapak1-scripts.pk3
PK3_MEDIA   := build/rwapak2-media.pk3
PK3_MODELS  := build/rwapak3-models.pk3
PK3_MAPS    := build/rwapak4-maps.pk3
PK3_Q3COMPAT := build/rwapak5-q3compat.pk3
PK3_VM      := build/rwapak6-vm.pk3
PK3S        := $(PK3_SCRIPTS) $(PK3_MEDIA) $(PK3_MODELS) $(PK3_MAPS) $(PK3_Q3COMPAT) $(PK3_VM)

STAGE_SCRIPTS := build/stage-rwapak1-scripts
STAGE_MEDIA   := build/stage-rwapak2-media
STAGE_MODELS  := build/stage-rwapak3-models
STAGE_MAPS    := build/stage-rwapak4-maps
STAGE_Q3COMPAT := build/stage-rwapak5-q3compat
STAGE_VM      := build/stage-rwapak6-vm

# RWA: packer writes a deflate-9 pk3. Same compression level as the old
# `zip -r -9` single-pak rule; does not require Info-ZIP.
PACK_PK3    := python3 pack-pk3.py

BINS := reqwa.x64 reqwa.ded.x64 reqwa_opengl_$(ARCH).so reqwa_vulkan_$(ARCH).so

# RWA: sources that go into rwapak1-scripts.pk3 (for `make menus` rebuilds)
SCRIPTS_SRC := assets/default.cfg docs/CREDITS.txt \
	$(ENGINE)/COPYING.txt $(ENGINE)/id-readme.txt \
	$(ENGINE)/code/libogg/COPYING $(ENGINE)/code/libvorbis/COPYING \
	$(ENGINE)/code/libjpeg/README \
	docs/third-party/libsdl-COPYING docs/third-party/libcurl-COPYING \
	docs/third-party/monocypher-LICENSE.txt \
	$(wildcard assets/scripts/*) $(wildcard assets/botfiles/*) $(wildcard assets/botfiles/*/*) \
	$(wildcard assets/mappool*.txt)
# RWA: assets/mappool.txt above is the default server_mapPoolFile (pak root);
# assets/mappool_<mode>.txt are the per-mode pools the Practice menu picks.
# Only runtime files and license-required texts ship; every other doc
# (README, INSTALL, cvar docs, example cfgs, pools) stays in the repo.

# RWA: dedicated server config, installed loose to baserwa/ (never packed);
# the engine embeds the same text as the default it writes when missing
SERVERCFG   := assets/rwaserver.cfg
SERVERCFG_H := $(ENGINE)/code/qcommon/rwa_servercfg.h
# RWA: editable dedicated server launcher, installed loose next to reqwa.ded.x64
RUNSERVER   := runserver.sh

# RWA: credit / license texts (the only docs that ship) packed into
# rwapak1-scripts.pk3 under docs/
# (copied from their single source files at pak time, not duplicated in assets/)
# $1 = stage directory
define STAGE_DOCS
	@mkdir -p $(1)/docs/third-party
	@cp -a docs/CREDITS.txt $(1)/docs/CREDITS.txt
	@cp -a $(ENGINE)/COPYING.txt $(1)/docs/COPYING.txt
	@cp -a $(ENGINE)/id-readme.txt $(1)/docs/id-readme.txt
	@cp -a $(ENGINE)/code/libogg/COPYING $(1)/docs/third-party/libogg-COPYING
	@cp -a $(ENGINE)/code/libvorbis/COPYING $(1)/docs/third-party/libvorbis-COPYING
	@cp -a $(ENGINE)/code/libjpeg/README $(1)/docs/third-party/libjpeg-README
	@cp -a docs/third-party/libsdl-COPYING $(1)/docs/third-party/libsdl-COPYING
	@cp -a docs/third-party/libcurl-COPYING $(1)/docs/third-party/libcurl-COPYING
	@cp -a docs/third-party/michroma-OFL.txt $(1)/docs/third-party/michroma-OFL.txt
	@cp -a docs/third-party/jetbrainsmono-OFL.txt $(1)/docs/third-party/jetbrainsmono-OFL.txt
	@cp -a docs/third-party/stb-LICENSE.txt $(1)/docs/third-party/stb-LICENSE.txt
	@cp -a docs/third-party/monocypher-LICENSE.txt $(1)/docs/third-party/monocypher-LICENSE.txt
endef

.PHONY: all engine engine-ded gamecode pak menus compat dirs install ded clean help \
	install-bins install-ded install-pak install-cfg install-runserver servercfg-header servercfg-check
# RWA: install-cfg / servercfg-header / servercfg-check added above; no install-docs

all: engine gamecode pak install

help:
	@echo "make          - build everything and install to $(PREFIX)"
	@echo "make pak      - build the six baserwa paks into build/"
	@echo "make menus    - repack already-built QVMs into rwapak6-vm.pk3"
	@echo "                 (also rebuilds rwapak1-scripts.pk3 if default.cfg,"
	@echo "                 assets/scripts/, mappool.txt, or packed license/credit texts changed)"	# RWA: single pool file; no packed readme
	@echo "make compat   - build rwapak5-q3compat.pk3 and copy it to $(PREFIX)/baserwa"
	@echo "make ded      - build only the dedicated server, QVMs and six paks;"
	@echo "                 install reqwa.ded.x64, the paks, and rwaserver.cfg and runserver.sh (if missing) to $(PREFIX)"
	@echo "make servercfg-header - regenerate the engine's default rwaserver.cfg from assets/rwaserver.cfg"	# RWA
	@echo "make install  - copy bins, the six paks, play.sh, and rwaserver.cfg and runserver.sh (if missing) to $(PREFIX)"	# RWA: no loose docs
	@echo "make install-runserver - install runserver.sh to $(PREFIX) only if missing"

# RWA: regenerate the embedded default rwaserver.cfg first
engine: $(SERVERCFG_H)
	$(MAKE) -C $(ENGINE) -j$(JOBS)

# RWA: dedicated server only. BUILD_CLIENT=0 skips the client and both
# renderers, so libcurl, SDL2, X11 and Mesa headers are not required.
engine-ded: $(SERVERCFG_H)
	$(MAKE) -C $(ENGINE) BUILD_CLIENT=0 USE_CURL=0 -j$(JOBS)

# RWA: engine header with the default rwaserver.cfg text (committed; regenerated
# whenever assets/rwaserver.cfg changes). servercfg-check only verifies it.
$(SERVERCFG_H): $(SERVERCFG) gen-servercfg-h.py
	python3 gen-servercfg-h.py $(SERVERCFG) $(SERVERCFG_H)

servercfg-header:
	python3 gen-servercfg-h.py $(SERVERCFG) $(SERVERCFG_H)

servercfg-check:
	python3 gen-servercfg-h.py --check $(SERVERCFG) $(SERVERCFG_H)

gamecode:
	$(MAKE) -C $(QVMDIR) dirs vm/qagame.qvm vm/cgame.qvm vm/ui.qvm

# RWA: always rebuild the six shipping paks so `make pak` is authoritative
pak: gamecode
	@rm -f $(PK3S)
	@# RWA: old VM pak name (now rwapak6-vm.pk3) and leftover empty TA placeholder from older builds
	@rm -f build/rwapak5-vm.pk3 build/rwapak5-ta.pk3
	@rm -rf build/stage-rwapak5-vm
	$(MAKE) $(PK3S)

$(PK3_SCRIPTS): $(SCRIPTS_SRC)
	@rm -rf $(STAGE_SCRIPTS)
	@mkdir -p $(STAGE_SCRIPTS)
	@cp -a assets/default.cfg $(STAGE_SCRIPTS)/default.cfg
	@# RWA: never pack the writable config
	@rm -f $(STAGE_SCRIPTS)/rwaconfig.cfg $(STAGE_SCRIPTS)/rwaserver.cfg $(STAGE_SCRIPTS)/rwaconfig_server.cfg $(STAGE_SCRIPTS)/server.cfg
	@if [ -d assets/scripts ]; then cp -a assets/scripts $(STAGE_SCRIPTS)/scripts; fi
	@if [ -d assets/botfiles ]; then cp -a assets/botfiles $(STAGE_SCRIPTS)/botfiles; fi
	@cp -a assets/mappool*.txt $(STAGE_SCRIPTS)/	# RWA: default server_mapPoolFile + per-mode Practice pools
	$(call STAGE_DOCS,$(STAGE_SCRIPTS))
	@$(PACK_PK3) $(STAGE_SCRIPTS) "$(CURDIR)/$(PK3_SCRIPTS)"
	@echo "created $(PK3_SCRIPTS)"

$(PK3_MEDIA):
	@rm -rf $(STAGE_MEDIA)
	@mkdir -p $(STAGE_MEDIA)
	@# RWA: art and sound; font metric .cfg files under gfx/ stay with the art
	@# RWA: video/ holds the RWA startup intro (rwa_intro.RoQ)
	@# RWA: env/ (skyboxes), sprites/ and music/ come with the OpenArena assets
	@# RWA: misc/ holds misc/medplat2.wav, the path ce1m7 names on its doors and button
	@for d in textures team_icon menu gfx icons ui sound video env sprites music fonts misc; do \
		if [ -e assets/$$d ]; then cp -a assets/$$d $(STAGE_MEDIA)/$$d; fi; \
	done
	@$(PACK_PK3) $(STAGE_MEDIA) "$(CURDIR)/$(PK3_MEDIA)"
	@echo "created $(PK3_MEDIA)"

$(PK3_MODELS):
	@rm -rf $(STAGE_MODELS)
	@mkdir -p $(STAGE_MODELS)
	@if [ -d assets/models ]; then cp -a assets/models $(STAGE_MODELS)/models; fi
	@$(PACK_PK3) $(STAGE_MODELS) "$(CURDIR)/$(PK3_MODELS)"
	@echo "created $(PK3_MODELS)"

# RWA: OpenArena maps (.bsp/.aas) and their levelshots
$(PK3_MAPS):
	@rm -rf $(STAGE_MAPS)
	@mkdir -p $(STAGE_MAPS)
	@for d in maps levelshots; do \
		if [ -e assets/$$d ]; then cp -a assets/$$d $(STAGE_MAPS)/$$d; fi; \
	done
	@$(PACK_PK3) $(STAGE_MAPS) "$(CURDIR)/$(PK3_MAPS)"
	@echo "created $(PK3_MAPS)"

# RWA: clean-room Q3/Q3TA compatibility assets (textures, env, gfx, sprites,
# mapobject skins and MD3s, scripts/q3compat_*.shader, README-q3compat.txt).
# q3compat-reference/ (MD3 sources, comparison sheets, provenance) is never packed.
$(PK3_Q3COMPAT): $(shell find q3compat -type f | sort)
	@rm -rf $(STAGE_Q3COMPAT)
	@mkdir -p $(STAGE_Q3COMPAT)
	@cp -a q3compat/. $(STAGE_Q3COMPAT)/
	@$(PACK_PK3) $(STAGE_Q3COMPAT) "$(CURDIR)/$(PK3_Q3COMPAT)"
	@echo "created $(PK3_Q3COMPAT)"

$(PK3_VM): $(QVMDIR)/vm/qagame.qvm $(QVMDIR)/vm/cgame.qvm $(QVMDIR)/vm/ui.qvm
	@rm -rf $(STAGE_VM)
	@mkdir -p $(STAGE_VM)/vm
	@cp -a $(QVMDIR)/vm/*.qvm $(STAGE_VM)/vm/
	@$(PACK_PK3) $(STAGE_VM) "$(CURDIR)/$(PK3_VM)"
	@echo "created $(PK3_VM)"

# RWA: repack only. Menus live in ui.qvm, so this always rebuilds rwapak6-vm.pk3.
# rwapak1-scripts.pk3 is rebuilt only when default.cfg, assets/scripts/,
# botfiles/, assets/mappool.txt, or the packed credit/license
# texts are newer than the pak
# (Make dependency on SCRIPTS_SRC). Media and models are left
# alone — run `make pak` to refresh those.
# RWA: build only the clean-room compatibility pak and install that one file
compat: $(PK3_Q3COMPAT)
	@mkdir -p $(PREFIX)/baserwa
	cp -v $(PK3_Q3COMPAT) $(PREFIX)/baserwa/

menus:
	@test -f $(QVMDIR)/vm/ui.qvm || { echo "run: make gamecode   first"; exit 1; }
	@rm -f $(PK3_VM)
	$(MAKE) $(PK3_VM)
	$(MAKE) $(PK3_SCRIPTS)
	@test -f $(PK3_MEDIA) && test -f $(PK3_MODELS) || { \
		echo "run: make pak   first (media/models paks are missing)"; exit 1; }
	@$(MAKE) install-pak
	@echo "rwapak6-vm.pk3 updated"

dirs:
	mkdir -p $(PREFIX)/baserwa \
	         $(PREFIX)/maps

# RWA: dedicated-server install. Copies reqwa.ded.x64 only; does not need
# reqwa.x64, the renderer libraries, or play.sh.
ded: dirs engine-ded pak install-ded install-pak install-cfg install-runserver

install-ded: dirs engine-ded
	@test -f "$(ENGINE_OUT)/reqwa.ded.x64" || { echo "missing $(ENGINE_OUT)/reqwa.ded.x64"; exit 1; }
	cp -v "$(ENGINE_OUT)/reqwa.ded.x64" "$(PREFIX)/"

install: dirs engine pak install-bins install-pak play.sh install-cfg install-runserver	# RWA: + install-cfg; no loose docs
	# RWA: drop leftover loose docs from older installs (no longer shipped)
	rm -f $(PREFIX)/README.txt $(PREFIX)/CREDITS.txt

install-bins: dirs
	@for f in $(BINS); do \
		if [ -f "$(ENGINE_OUT)/$$f" ]; then cp -v "$(ENGINE_OUT)/$$f" "$(PREFIX)/"; fi; \
	done

# RWA: install the six shipping paks; drop the old single rwapak0.pk3 and earlier leftovers
install-pak: dirs $(PK3S)
	rm -f $(PREFIX)/baserwa/zz_ui.pk3 \
	      $(PREFIX)/baserwa/zzrwa.pk3 \
	      $(PREFIX)/baserwa/zz_rwa.pk3 \
	      $(PREFIX)/baserwa/pak3a.pk3 \
	      $(PREFIX)/baserwa/z_ta.pk3 \
	      $(PREFIX)/baserwa/rwapak1.pk3 \
	      $(PREFIX)/baserwa/rwapak0.pk3
	# RWA: drop the old rwapak5-vm.pk3 name (now rwapak6-vm.pk3) and the empty TA placeholder
	rm -f $(PREFIX)/baserwa/rwapak5-vm.pk3 $(PREFIX)/baserwa/rwapak5-ta.pk3
	cp -v $(PK3S) $(PREFIX)/baserwa/

# RWA: rwaserver.cfg goes loose into baserwa/; an admin's edited copy is kept
install-cfg: dirs
	@if [ -f $(PREFIX)/baserwa/rwaserver.cfg ]; then \
		echo "kept existing $(PREFIX)/baserwa/rwaserver.cfg"; \
	else cp -v $(SERVERCFG) $(PREFIX)/baserwa/rwaserver.cfg; fi

# RWA: runserver.sh goes loose into PREFIX/; an admin's edited copy is kept
install-runserver: dirs
	@if [ -e "$(PREFIX)/runserver.sh" ] || [ -L "$(PREFIX)/runserver.sh" ]; then \
		echo "kept existing $(PREFIX)/runserver.sh"; \
	else cp -v $(RUNSERVER) "$(PREFIX)/runserver.sh" && chmod 755 "$(PREFIX)/runserver.sh"; fi

play.sh: dirs
	@printf '%s\n' \
	  '#!/bin/sh' \
	  'ROOT="$$(cd "$$(dirname "$$0")" && pwd)"' \
	  'exec "$$ROOT/reqwa.x64" +set fs_basepath "$$ROOT" +set fs_homepath "$$ROOT" "$$@"' \
	  > $(PREFIX)/play.sh
	chmod +x $(PREFIX)/play.sh
	@echo "wrote $(PREFIX)/play.sh"

clean:
	$(MAKE) -C $(ENGINE) clean
	$(MAKE) -C $(QVMDIR) clean
	rm -rf build
