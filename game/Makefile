GAME_VERSION ?= EMERALD
TITLE        ?= POKEMON EMER
GAME_CODE    ?= BPEE
BUILD_NAME   ?= emerald
MAP_VERSION  ?= emerald

# E2E always builds the Wayfarer product. Resolve it before setup prerequisites
# run: the outer `make e2e` otherwise defaults to Emerald and can generate
# shared map includes without Wayfarer's source-constant aliases before the
# Wayfarer E2E submake begins.
ifneq (,$(filter e2e,$(MAKECMDGOALS)))
	GAME_VERSION 	:= POKEMON_WAYFARER
	TITLE       	:= WAYFARER
	GAME_CODE   	:= BWFE
	BUILD_NAME  	:= wayfarer
	MAP_VERSION 	:= wayfarer
else
ifeq (firered, $(or $(BUILD), $(MAKECMDGOALS)))
  	GAME_VERSION 	:= FIRERED
	TITLE       	:= POKEMON FIRE
	GAME_CODE   	:= BPRE
	BUILD_NAME  	:= firered
	MAP_VERSION 	:= firered
else
ifeq (leafgreen, $(or $(BUILD), $(MAKECMDGOALS)))
	GAME_VERSION 	:= LEAFGREEN
	TITLE       	:= POKEMON LEAF
	GAME_CODE   	:= BPGE
	BUILD_NAME  	:= leafgreen
	MAP_VERSION 	:= firered
else
ifeq (hns, $(or $(BUILD), $(MAKECMDGOALS)))
	GAME_VERSION 	:= POKEMON_HNS
	TITLE       	:= POKEMON HNS
	GAME_CODE   	:= BPEE
	BUILD_NAME  	:= hns
	MAP_VERSION 	:= hns
else
ifeq (wayfarer, $(or $(BUILD), $(MAKECMDGOALS)))
	GAME_VERSION 	:= POKEMON_WAYFARER
	TITLE       	:= WAYFARER
	GAME_CODE   	:= BWFE
	BUILD_NAME  	:= wayfarer
	MAP_VERSION 	:= wayfarer
endif
endif
endif
endif
endif

MAP_LAYOUT_STORAGE ?= $(if $(filter wayfarer,$(BUILD_NAME)),hybrid,raw)
MAP_LAYOUT_STORAGE_BUILD_SUFFIX := $(if $(filter raw,$(MAP_LAYOUT_STORAGE)),,-$(MAP_LAYOUT_STORAGE))

# GBA rom header
MAKER_CODE  := 01
REVISION    := 0
KEEP_TEMPS  ?= 0

# `File name`.gba
FILE_NAME := poke$(BUILD_NAME)
BUILD_DIR := build

# Compares the ROM to a checksum of the original - only makes sense using when non-modern
COMPARE     ?= 0
# Executes the Test Runner System that checks that all mechanics work as expected
TEST         ?= 0
# Builds the playable test ROM used by the external SkyEmu suite.
E2E          ?= 0
# Enables -fanalyzer C flag to analyze in depth potential UBs
ANALYZE      ?= 0
# Count unused warnings as errors. Used by RH-Hideout's repo
UNUSED_ERROR ?= 0
# Count deprecated warnings as errors. Used by RH-Hideout's repo
DEPRECATED_ERROR ?= 0
# Adds -Og and -g flags, which optimize the build for debugging and include debug info respectively
DEBUG        ?= 0
# Adds -flto flag, which increases link time but results in a more efficient binary (especially in audio processing)
LTO          ?= 0
# Makes an optimized build for release, also enabling NDEBUG macro and disabling other debugging features
# Enables LTO by default, but can be changed in the config.mk file
RELEASE      ?= 0

ifeq (compare,$(MAKECMDGOALS))
  COMPARE := 1
endif
ifeq (check,$(MAKECMDGOALS))
  TEST := 1
endif
ifeq (debug,$(MAKECMDGOALS))
  DEBUG := 1
endif
ifneq (,$(filter release tidyrelease,$(MAKECMDGOALS)))
  RELEASE := 1
endif

include config.mk

# Standalone products retain their original hardware compatibility.
LEGACY_MULTIBOOT_CAPABILITIES := ENABLE_COLOSSEUM_MULTIBOOT ENABLE_BERRY_GLITCH_FIX_MULTIBOOT ENABLE_EREADER_TRANSFER
ifeq ($(GAME_VERSION),POKEMON_WAYFARER)
LEGACY_MULTIBOOT_DEFAULT := 0
else
LEGACY_MULTIBOOT_DEFAULT := 1
endif
$(foreach capability,$(LEGACY_MULTIBOOT_CAPABILITIES),$(eval $(capability) ?= $(LEGACY_MULTIBOOT_DEFAULT)))
$(foreach capability,$(LEGACY_MULTIBOOT_CAPABILITIES),$(if $(and $(filter 1,$(words $($(capability)))),$(filter 0 1,$($(capability)))),,$(error $(capability) must be 0 or 1)))
ifeq ($(GAME_VERSION),POKEMON_WAYFARER)
$(foreach capability,$(LEGACY_MULTIBOOT_CAPABILITIES),$(if $(filter 1,$($(capability))),$(error Wayfarer requires $(capability)=0)))
endif

# Default make rule
all: rom

# Toolchain selection
TOOLCHAIN := $(DEVKITARM)
# don't use dkP's base_tools anymore
# because the redefinition of $(CC) conflicts
# with when we want to use $(CC) to preprocess files
# thus, manually create the variables for the bin
# files, or use arm-none-eabi binaries on the system
# if dkP is not installed on this system
ifneq (,$(TOOLCHAIN))
  ifneq ($(wildcard $(TOOLCHAIN)/bin),)
    export PATH := $(TOOLCHAIN)/bin:$(PATH)
  endif
endif

PREFIX := arm-none-eabi-
OBJCOPY := $(PREFIX)objcopy
OBJDUMP := $(PREFIX)objdump
AS := $(PREFIX)as
LD := $(PREFIX)ld

EXE :=
ifeq ($(OS),Windows_NT)
  EXE := .exe
endif

CPP := $(PREFIX)cpp

ifeq ($(RELEASE),1)
	FILE_NAME := $(FILE_NAME)-release
endif
ifeq ($(E2E),1)
	FILE_NAME := pokemon-wayfarer-e2e
endif

ROM_NAME := $(FILE_NAME).gba
OBJ_DIR_NAME := $(BUILD_DIR)/$(BUILD_NAME)$(MAP_LAYOUT_STORAGE_BUILD_SUFFIX)
OBJ_DIR_NAME_TEST := $(BUILD_DIR)/$(BUILD_NAME)$(MAP_LAYOUT_STORAGE_BUILD_SUFFIX)-test
OBJ_DIR_NAME_E2E := $(BUILD_DIR)/$(BUILD_NAME)$(MAP_LAYOUT_STORAGE_BUILD_SUFFIX)-e2e
OBJ_DIR_NAME_DEBUG := $(BUILD_DIR)/$(BUILD_NAME)$(MAP_LAYOUT_STORAGE_BUILD_SUFFIX)-debug
OBJ_DIR_NAME_RELEASE := $(BUILD_DIR)/$(BUILD_NAME)$(MAP_LAYOUT_STORAGE_BUILD_SUFFIX)-release

ELF_NAME := $(ROM_NAME:.gba=.elf)
MAP_NAME := $(ROM_NAME:.gba=.map)
TESTELF = $(ROM_NAME:.gba=-test.elf)
HEADLESSELF = $(ROM_NAME:.gba=-test-headless.elf)

# Pick our active variables
ROM := $(ROM_NAME)
ifeq ($(TESTELF),$(MAKECMDGOALS))
  TEST := 1
endif
ifeq ($(TEST), 0)
  OBJ_DIR := $(OBJ_DIR_NAME)
else
  OBJ_DIR := $(OBJ_DIR_NAME_TEST)
endif
ifeq ($(E2E),1)
  OBJ_DIR := $(OBJ_DIR_NAME_E2E)
endif
ifeq ($(DEBUG),1)
  OBJ_DIR := $(OBJ_DIR_NAME_DEBUG)
endif
ifeq ($(RELEASE),1)
  OBJ_DIR := $(OBJ_DIR_NAME_RELEASE)
endif
ELF := $(ROM:.gba=.elf)
MAP := $(ROM:.gba=.map)
SYM := $(ROM:.gba=.sym)
ROM_REPORT := $(ROM:.gba=-size.json)
RAM_REPORT := $(ROM:.gba=-ram.json)
TESTMAP = $(TESTELF:.elf=.map)
TEST_RAM_REPORT = $(TESTELF:.elf=-ram.json)
RAM_REPORT_DEPS := tools/ram_report/ram_report.py tools/ram_report/ram_budget.json
# The RAM budget (tools/ram_report/ram_budget.json) covers Wayfarer only: the
# playable ROM (with or without RELEASE=1) is "release", E2E=1 is "e2e", and
# the mechanics-test ELF is "test" (checked by `make check`). Debug and analyzer
# builds use -Og and never ship, so they are not budgeted; other products keep
# upstream's RAM layout and are not budgeted either.
RAM_REPORT_BUILD :=
ifeq ($(GAME_VERSION),POKEMON_WAYFARER)
ifneq ($(DEBUG),1)
ifneq ($(TEST),1)
ifeq ($(E2E),1)
RAM_REPORT_BUILD := e2e
else
RAM_REPORT_BUILD := release
endif
endif
endif
endif
E2E_ROM := pokemon-wayfarer-e2e.gba
E2E_SYM := pokemon-wayfarer-e2e.sym

WAYFARER_ROM_BASELINE ?=
# Set this to 1 only when deliberately creating the first report for a new
# baseline lineage. Normal release and CI builds must retain category deltas.
WAYFARER_ROM_BASELINE_BOOTSTRAP ?= 0
WAYFARER_ROM_BASELINE_DEFAULT := tools/rom_report/accepted_wayfarer_baseline.json
ROM_REPORT_BASELINE_ARGS :=
ROM_REPORT_BASELINE_DEP :=

ifneq (,$(filter-out 0 1,$(WAYFARER_ROM_BASELINE_BOOTSTRAP)))
$(error WAYFARER_ROM_BASELINE_BOOTSTRAP must be 0 or 1)
endif
ifneq (,$(WAYFARER_ROM_BASELINE))
ifeq ($(WAYFARER_ROM_BASELINE_BOOTSTRAP),1)
$(error WAYFARER_ROM_BASELINE and WAYFARER_ROM_BASELINE_BOOTSTRAP=1 are mutually exclusive)
endif
endif
ifneq (,$(or $(WAYFARER_ROM_BASELINE),$(filter 1,$(WAYFARER_ROM_BASELINE_BOOTSTRAP))))
ifneq ($(GAME_VERSION),POKEMON_WAYFARER)
$(error Wayfarer ROM baseline options require BUILD=wayfarer)
endif
ifneq ($(RELEASE),1)
$(error Wayfarer ROM baseline options require a release build)
endif
endif
ifeq ($(GAME_VERSION),POKEMON_WAYFARER)
ifeq ($(RELEASE),1)
ifeq ($(WAYFARER_ROM_BASELINE_BOOTSTRAP),1)
ROM_REPORT_BASELINE_ARGS := --bootstrap-baseline
else
ifneq (,$(WAYFARER_ROM_BASELINE))
ROM_REPORT_BASELINE_ARGS := --baseline $(WAYFARER_ROM_BASELINE)
ROM_REPORT_BASELINE_DEP := $(WAYFARER_ROM_BASELINE)
else
ROM_REPORT_BASELINE_ARGS := --baseline $(WAYFARER_ROM_BASELINE_DEFAULT)
ROM_REPORT_BASELINE_DEP := $(WAYFARER_ROM_BASELINE_DEFAULT)
endif
endif
endif
endif

# Commonly used directories
C_SUBDIR = src
ASM_SUBDIR = asm
DATA_SRC_SUBDIR = src/data
DATA_ASM_SUBDIR = data
MID_SUBDIR = sound/songs/midi
GBS_SUBDIR = sound/songs/gbs
TEST_SUBDIR = test

C_BUILDDIR = $(OBJ_DIR)/$(C_SUBDIR)
ASM_BUILDDIR = $(OBJ_DIR)/$(ASM_SUBDIR)
DATA_ASM_BUILDDIR = $(OBJ_DIR)/$(DATA_ASM_SUBDIR)
MID_BUILDDIR = $(OBJ_DIR)/$(MID_SUBDIR)
GBS_BUILDDIR = $(OBJ_DIR)/$(GBS_SUBDIR)
TEST_BUILDDIR = $(OBJ_DIR)/$(TEST_SUBDIR)

SHELL := bash -o pipefail

# Set flags for tools
ASFLAGS := -mcpu=arm7tdmi -march=armv4t -meabi=5 --defsym MODERN=1 --defsym $(GAME_VERSION)=1
ifeq ($(GAME_VERSION),POKEMON_WAYFARER)
  override ASFLAGS += --defsym POKEMON_HNS=1
endif

INCLUDE_DIRS := include
INCLUDE_CPP_ARGS := $(INCLUDE_DIRS:%=-iquote %)
INCLUDE_SCANINC_ARGS := $(INCLUDE_DIRS:%=-I %)

ifeq ($(DEBUG),1)
O_LEVEL ?= g
else
O_LEVEL ?= 2
endif
CPPFLAGS := $(INCLUDE_CPP_ARGS) -Wno-trigraphs -DMODERN=1 -DTESTING=$(TEST) -D$(GAME_VERSION) -std=gnu17
override CPPFLAGS += $(foreach capability,$(LEGACY_MULTIBOOT_CAPABILITIES),-D$(capability)=$($(capability)))
ifeq ($(GAME_VERSION),POKEMON_WAYFARER)
  override CPPFLAGS += -DPOKEMON_HNS
endif
ifeq ($(E2E),1)
  override CPPFLAGS += -DE2E_TESTING=1
endif
ifeq ($(RELEASE),1)
	override CPPFLAGS += -DRELEASE
	ifeq ($(USE_LTO_ON_RELEASE),1)
		LTO := 1
	endif
endif
ARMCC := $(PREFIX)gcc
PATH_ARMCC := PATH="$(PATH)" $(ARMCC)
CC1 := $(shell $(PATH_ARMCC) --print-prog-name=cc1) -quiet

override CFLAGS += -mthumb -mthumb-interwork -O$(O_LEVEL) -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -Wno-pointer-to-int-cast -std=gnu17 -Werror -Wall -Wno-strict-aliasing -Wno-attribute-alias -Woverride-init -Wnonnull -Wenum-conversion

ifneq ($(LTO),0)
  ifneq ($(TEST),1)
    override CFLAGS += -flto=auto -fno-fat-lto-objects -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections
  endif
endif

ifeq ($(ANALYZE),1)
  override CFLAGS += -fanalyzer
endif
# Only throw an error for unused elements if its RH-Hideout's repo
ifeq ($(UNUSED_ERROR),0)
  ifneq ($(GITHUB_REPOSITORY_OWNER),rh-hideout)
    override CFLAGS += -Wno-error=unused-variable -Wno-error=unused-const-variable -Wno-error=unused-parameter -Wno-error=unused-function -Wno-error=unused-but-set-parameter -Wno-error=unused-but-set-variable -Wno-error=unused-value -Wno-error=unused-local-typedefs
  endif
endif

ifneq (,$(filter $(GAME_VERSION),POKEMON_HNS POKEMON_WAYFARER))
  override CFLAGS += -Wno-error=override-init
endif

ifeq ($(DEPRECATED_ERROR),0)
  ifneq ($(GITHUB_REPOSITORY_OWNER),rh-hideout)
    override CFLAGS += -Wno-error=deprecated-declarations
  endif
endif

LIBPATH := -L "$(dir $(shell $(PATH_ARMCC) -mthumb -print-file-name=libgcc.a))" -L "$(dir $(shell $(PATH_ARMCC) -mthumb -print-file-name=libnosys.a))" -L "$(dir $(shell $(PATH_ARMCC) -mthumb -print-file-name=libc.a))"
LIB := $(LIBPATH) -lc -lnosys -lgcc -L../../libagbsyscall -lagbsyscall
# Enable debug info if set
ifeq ($(DINFO),1)
  override CFLAGS += -g
else
  ifeq ($(DEBUG),1)
    override CFLAGS += -g
  endif
endif

ifeq ($(NOOPT),1)
override CFLAGS := $(filter-out -O1 -Og -O2,$(CFLAGS))
override CFLAGS += -O0
endif

# Variable filled out in other make files
AUTO_GEN_TARGETS :=
include make_tools.mk
# Tool executables
SMOLTM       := $(TOOLS_DIR)/compresSmol/compresSmolTilemap$(EXE)
SMOL         := $(TOOLS_DIR)/compresSmol/compresSmol$(EXE)
GFX          := $(TOOLS_DIR)/gbagfx/gbagfx$(EXE)
WAV2AGB      := $(TOOLS_DIR)/wav2agb/wav2agb$(EXE)
MID          := $(TOOLS_DIR)/mid2agb/mid2agb$(EXE)
SCANINC      := $(TOOLS_DIR)/scaninc/scaninc$(EXE)
PREPROC      := $(TOOLS_DIR)/preproc/preproc$(EXE)
RAMSCRGEN    := $(TOOLS_DIR)/ramscrgen/ramscrgen$(EXE)
FIX          := $(TOOLS_DIR)/gbafix/gbafix$(EXE)
MAPJSON      := $(TOOLS_DIR)/mapjson/mapjson$(EXE)
JSONPROC     := $(TOOLS_DIR)/jsonproc/jsonproc$(EXE)
TRAINERPROC  := $(TOOLS_DIR)/trainerproc/trainerproc$(EXE)
PATCHELF     := $(TOOLS_DIR)/patchelf/patchelf$(EXE)
#poryscript
#SCRIPT    	 := $(TOOLS_DIR)/poryscript/poryscript$(EXE)
ifeq ($(shell uname),Darwin)
    ROMTEST ?= $(shell command -v mgba-rom-test-mac 2>/dev/null || echo $(TOOLS_DIR)/mgba/mgba-rom-test-mac)
    ROMTESTHYDRA := $(shell command -v mgba-rom-test-hydra 2>/dev/null || echo $(TOOLS_DIR)/mgba-rom-test-hydra/mgba-rom-test-hydra)
else ifeq ($(shell uname),Linux)
    ROMTEST ?= $(shell command -v mgba-rom-test 2>/dev/null || echo $(TOOLS_DIR)/mgba/mgba-rom-test)
    ROMTESTHYDRA := $(shell command -v mgba-rom-test-hydra 2>/dev/null || echo $(TOOLS_DIR)/mgba-rom-test-hydra/mgba-rom-test-hydra)
else
    ROMTEST ?= $(TOOLS_DIR)/mgba/mgba-rom-test$(EXE)
    ROMTESTHYDRA := $(TOOLS_DIR)/mgba-rom-test-hydra/mgba-rom-test-hydra$(EXE)
endif

# Learnset helper is a Python script
LEARNSET_HELPERS_DIR := $(TOOLS_DIR)/learnset_helpers
LEARNSET_HELPERS_DATA_DIR := $(LEARNSET_HELPERS_DIR)/porymoves_files
LEARNSET_HELPERS_BUILD_DIR := $(LEARNSET_HELPERS_DIR)/build
LEARNSET_HELPERS_BUILD_VERSION := $(LEARNSET_HELPERS_BUILD_DIR)/.game_version.$(GAME_VERSION)
LEARNSET_HELPERS_BUILD_VERSIONS := $(LEARNSET_HELPERS_BUILD_DIR)/.game_version.POKEMON_EMERALD $(LEARNSET_HELPERS_BUILD_DIR)/.game_version.FIRERED $(LEARNSET_HELPERS_BUILD_DIR)/.game_version.LEAFGREEN $(LEARNSET_HELPERS_BUILD_DIR)/.game_version.POKEMON_HNS $(LEARNSET_HELPERS_BUILD_DIR)/.game_version.POKEMON_WAYFARER
.NOTINTERMEDIATE: $(LEARNSET_HELPERS_BUILD_VERSION)
ALL_LEARNABLES_JSON := $(DATA_SRC_SUBDIR)/pokemon/all_learnables.json
ALL_TUTORS_JSON := $(LEARNSET_HELPERS_BUILD_DIR)/all_tutors.json
ALL_TEACHING_TYPES_JSON := $(LEARNSET_HELPERS_BUILD_DIR)/all_teaching_types.json

# wild_encounters.h is generated by a Python script
WILD_ENCOUNTERS_TOOL_DIR := $(TOOLS_DIR)/wild_encounters
WILD_ENCOUNTERS_V2_DATA_DIR := $(DATA_SRC_SUBDIR)/wild_encounters_v2
WILD_ENCOUNTERS_V2_CHECK_STAMP := $(BUILD_DIR)/wild-encounters-v2-check.stamp
WAYFARER_HOENN_CONTENT_TOOL_DIR := $(TOOLS_DIR)/wayfarer_hoenn_content
WAYFARER_HOENN_CONTENT_MANIFEST := $(BUILD_DIR)/wayfarer-hoenn-content-manifest.json
WAYFARER_HOENN_ENTRY_TOOL_DIR := $(TOOLS_DIR)/wayfarer_hoenn_entry
WAYFARER_HOENN_ENTRY_AUDIT := $(BUILD_DIR)/wayfarer-hoenn-entry-audit.json
WAYFARER_SEVII_PORT_TOOL_DIR := $(TOOLS_DIR)/wayfarer_sevii_port
WAYFARER_SEVII_PORT_AUDIT := $(BUILD_DIR)/wayfarer-sevii-port-audit.json
AUTO_GEN_TARGETS += $(DATA_SRC_SUBDIR)/wild_encounters.h
AUTO_GEN_TARGETS += $(DATA_SRC_SUBDIR)/wild_swarms.h

MISC_TOOL_DIR := $(TOOLS_DIR)/misc
AUTO_GEN_TARGETS +=  $(INCLUDE_DIRS)/constants/script_commands.h

# The v2 table checker (rules, carriers, terrain coverage) gates the header; it reruns only when its inputs change.
WILD_ENCOUNTERS_V2_CHECK_DEPS := $(wildcard $(WILD_ENCOUNTERS_V2_DATA_DIR)/*.json) $(WILD_ENCOUNTERS_TOOL_DIR)/v2/check.py ../.product/specs/prowlers.md $(WILD_ENCOUNTERS_TOOL_DIR)/v2/hm_data/wild-encounters-v2/roster_v2.json
$(WILD_ENCOUNTERS_V2_CHECK_STAMP): $(WILD_ENCOUNTERS_V2_CHECK_DEPS)
	@mkdir -p $(dir $@)
	PYTHONDONTWRITEBYTECODE=1 python3 $(WILD_ENCOUNTERS_TOOL_DIR)/v2/check.py
	@touch $@

$(DATA_SRC_SUBDIR)/wild_encounters.h: $(WILD_ENCOUNTERS_V2_CHECK_STAMP) $(DATA_SRC_SUBDIR)/wild_encounters.json $(wildcard $(WILD_ENCOUNTERS_V2_DATA_DIR)/*.json) ../.product/specs/prowlers.md ../.product/specs/reach-assignments.md $(DATA_SRC_SUBDIR)/standard_rod_fishing.json $(WILD_ENCOUNTERS_TOOL_DIR)/wild_encounters_to_header.py $(WILD_ENCOUNTERS_TOOL_DIR)/v2/v2_emit.py $(INCLUDE_DIRS)/config/overworld.h $(INCLUDE_DIRS)/constants/rtc.h $(INCLUDE_DIRS)/constants/species.h
	python3 $(WILD_ENCOUNTERS_TOOL_DIR)/wild_encounters_to_header.py

# The generator checks the daily swarm lists against the v2 tables and refuses to write bad ones.
$(DATA_SRC_SUBDIR)/wild_swarms.h: $(DATA_SRC_SUBDIR)/wild_swarms.json $(DATA_SRC_SUBDIR)/standard_rod_fishing.json $(wildcard $(WILD_ENCOUNTERS_V2_DATA_DIR)/*.json) ../.product/specs/prowlers.md $(WILD_ENCOUNTERS_TOOL_DIR)/v2/swarms.py $(WILD_ENCOUNTERS_TOOL_DIR)/v2/v2_emit.py $(INCLUDE_DIRS)/constants/species.h
	PYTHONDONTWRITEBYTECODE=1 python3 $(WILD_ENCOUNTERS_TOOL_DIR)/v2/swarms.py

$(INCLUDE_DIRS)/constants/script_commands.h: $(MISC_TOOL_DIR)/make_scr_cmd_constants.py $(DATA_ASM_SUBDIR)/script_cmd_table.inc
	python3  $(MISC_TOOL_DIR)/make_scr_cmd_constants.py

PERL := perl
SHA1 := $(shell { command -v sha1sum || command -v shasum; } 2>/dev/null) -c

MAKEFLAGS += --no-print-directory

# Clear the default suffixes
.SUFFIXES:
# Don't delete intermediate files
.SECONDARY:
# Delete files that weren't built properly
.DELETE_ON_ERROR:

RULES_NO_SCAN += libagbsyscall clean clean-assets tidy tidymodern tidycheck tidyrelease generated clean-generated clean-teachables clean-teachables_intermediates emerald-traversal-static-test frlg-traversal-static-test hns-traversal-static-test surfable-pokemon-pixel-alias-test wild-encounter-scaling-test wild-encounters-v2-check wild-encounters-v2-hm-audit wayfarer-hoenn-content-test wayfarer-hoenn-content-audit wayfarer-hoenn-entry-test wayfarer-hoenn-entry-audit wayfarer-sevii-port-test wayfarer-sevii-port-audit rom-report-test ram-report-test
RULES_NO_SCAN += league-circuit-test johto-story-test trainer-party-scaling-generate trainer-party-scaling-test trainer-party-scaling-audit world-items-generate world-items-test world-items-audit world-trainers-generate world-trainers-test world-trainers-audit
RULES_NO_SCAN += summary-screen-test
RULES_NO_SCAN += wayfarer-phone-texts-test wayfarer-phone-texts-audit
RULES_NO_SCAN += wayfarer-sevii-content-test wayfarer-sevii-content-audit
RULES_NO_SCAN += legacy-multiboot-test
RULES_NO_SCAN += wayfarer-world-test wayfarer-world-report-test notable-haunts-audit notable-haunts-test
.PHONY: all rom agbcc modern compare check debug release
.PHONY: $(RULES_NO_SCAN)

infoshell = $(foreach line, $(shell $1 | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))

# Check if we need to scan dependencies based on the chosen rule OR user preference
NODEP ?= 0
# Check if we need to pre-build tools and generate assets based on the chosen rule.
SETUP_PREREQS ?= 1
# Disable dependency scanning for rules that don't need it.
ifneq (,$(MAKECMDGOALS))
  ifeq (,$(filter-out $(RULES_NO_SCAN),$(MAKECMDGOALS)))
    NODEP := 1
    SETUP_PREREQS := 0
  endif
endif

.SHELLSTATUS ?= 0

ifeq ($(SETUP_PREREQS),1)
  # If set on: Default target or a rule requiring a scan
  # Forcibly execute `make tools` since we need them for what we are doing.
  $(foreach line, $(shell $(MAKE) -f make_tools.mk | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Errors occurred while building tools. See error messages above for more details)
  endif
  # Oh and also generate mapjson sources before we use `SCANINC`.
  $(foreach line, $(shell $(MAKE) BUILD=$(BUILD_NAME) MAP_VERSION=$(MAP_VERSION) MAP_LAYOUT_STORAGE=$(MAP_LAYOUT_STORAGE) TEST=$(TEST) generated | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Errors occurred while generating map-related sources. See error messages above for more details)
  endif
endif

# Collect sources
C_SRCS_IN := $(wildcard $(C_SUBDIR)/*.c $(C_SUBDIR)/*/*.c $(C_SUBDIR)/*/*/*.c)
C_SRCS := $(foreach src,$(C_SRCS_IN),$(if $(findstring .inc.c,$(src)),,$(src)))
C_OBJS := $(patsubst $(C_SUBDIR)/%.c,$(C_BUILDDIR)/%.o,$(C_SRCS))

TEST_SRCS_IN := $(wildcard $(TEST_SUBDIR)/*.c $(TEST_SUBDIR)/*/*.c $(TEST_SUBDIR)/*/*/*.c)
TEST_SRCS := $(foreach src,$(TEST_SRCS_IN),$(if $(findstring .inc.c,$(src)),,$(src)))
TEST_OBJS := $(patsubst $(TEST_SUBDIR)/%.c,$(TEST_BUILDDIR)/%.o,$(TEST_SRCS))
TEST_OBJS_REL := $(patsubst $(OBJ_DIR)/%,%,$(TEST_OBJS))

C_ASM_SRCS := $(wildcard $(C_SUBDIR)/*.s $(C_SUBDIR)/*/*.s $(C_SUBDIR)/*/*/*.s)
C_ASM_OBJS := $(patsubst $(C_SUBDIR)/%.s,$(C_BUILDDIR)/%.o,$(C_ASM_SRCS))

ASM_SRCS := $(wildcard $(ASM_SUBDIR)/*.s)
ASM_OBJS := $(patsubst $(ASM_SUBDIR)/%.s,$(ASM_BUILDDIR)/%.o,$(ASM_SRCS))

DATA_ASM_SRCS := $(wildcard $(DATA_ASM_SUBDIR)/*.s)
DATA_ASM_OBJS := $(patsubst $(DATA_ASM_SUBDIR)/%.s,$(DATA_ASM_BUILDDIR)/%.o,$(DATA_ASM_SRCS))

MID_SRCS := $(wildcard $(MID_SUBDIR)/*.mid)
MID_OBJS := $(patsubst $(MID_SUBDIR)/%.mid,$(MID_BUILDDIR)/%.o,$(MID_SRCS))

GBS_SRCS := $(wildcard $(GBS_SUBDIR)/*.s) $(wildcard $(GBS_SUBDIR)/*/*.s)
GBS_OBJS := $(patsubst $(GBS_SUBDIR)/%.s,$(GBS_BUILDDIR)/%.o,$(GBS_SRCS))

OBJS     := $(C_OBJS) $(C_ASM_OBJS) $(ASM_OBJS) $(DATA_ASM_OBJS) $(MID_OBJS) $(GBS_OBJS)
OBJS_REL := $(patsubst $(OBJ_DIR)/%,%,$(OBJS))

SUBDIRS  := $(sort $(dir $(OBJS) $(dir $(TEST_OBJS))))
$(shell mkdir -p $(SUBDIRS))

# Make does not otherwise notice command-line capability changes in an existing
# object directory. Keep C and preprocessed assembly on the same configuration.
$(OBJ_DIR)/.legacy-multiboot-config: FORCE
	@echo '$(foreach capability,$(LEGACY_MULTIBOOT_CAPABILITIES),$(capability)=$($(capability)))' | cmp -s $@ - || echo '$(foreach capability,$(LEGACY_MULTIBOOT_CAPABILITIES),$(capability)=$($(capability)))' > $@

$(OBJS) $(TEST_OBJS): $(OBJ_DIR)/.legacy-multiboot-config

# Pretend rules that are actually flags defer to `make all`
modern: all
compare: all
debug: all
release: all
# Uncomment the next line, and then comment the 4 lines after it to reenable agbcc.
#agbcc: all
agbcc:
	@echo "'make agbcc' is deprecated as of pokeemerald-expansion 1.9 and will be removed in 1.10."
	@echo "Search for 'agbcc: all' in Makefile to reenable agbcc."
	@exit 1

LD_SCRIPT_TEST := ld_script_test.ld

$(OBJ_DIR)/ld_script_test.ld: $(LD_SCRIPT_TEST)
	cd $(OBJ_DIR) && sed "s#tools/#../../tools/#g" ../../$(LD_SCRIPT_TEST) > ld_script_test.ld

$(TESTELF): $(OBJ_DIR)/ld_script_test.ld $(OBJS) $(TEST_OBJS) libagbsyscall tools check-tools
	@echo "cd $(OBJ_DIR) && $(LD) -T ld_script_test.ld -o ../../$@ <objects> <test-objects> <lib>"
	@cd $(OBJ_DIR) && $(LD) $(TESTLDFLAGS) -Map ../../$(TESTMAP) -T ld_script_test.ld -o ../../$@ $(OBJS_REL) $(TEST_OBJS_REL) $(LIB)
	$(FIX) $@ -t"$(TITLE)" -c$(GAME_CODE) -m$(MAKER_CODE) -r$(REVISION) -d0 --silent
	$(PATCHELF) $(TESTELF) gTestRunnerArgv "$(TESTS:%*=%)\0"

ifeq ($(GITHUB_REPOSITORY_OWNER),rh-hideout)
TEST_SKIP_IS_FAIL := \x01
else
TEST_SKIP_IS_FAIL := \x00
endif

check: $(TESTELF) frlg-traversal-static-test hns-traversal-static-test summary-screen-test legacy-multiboot-test ram-report-test
ifeq ($(BUILD_NAME),wayfarer)
check: $(TEST_RAM_REPORT)
check: wayfarer-hoenn-content-audit wayfarer-hoenn-entry-audit wayfarer-sevii-port-audit
check: wayfarer-sinnoh-port-audit
check: league-circuit-test johto-story-test wayfarer-origin-test emerald-traversal-static-test
check: native-hm-windows-test wild-encounters-v2-check
check: wayfarer-hoenn-content-audit wayfarer-hoenn-entry-audit league-circuit-test trainer-party-scaling-audit trainer-party-scaling-test world-items-audit world-items-test world-trainers-audit world-trainers-test wayfarer-phone-texts-audit wayfarer-phone-texts-test
endif
	@cp $(TESTELF) $(HEADLESSELF)
	$(PATCHELF) $(HEADLESSELF) gTestRunnerHeadless '\x01' gTestRunnerSkipIsFail "$(TEST_SKIP_IS_FAIL)"
	$(ROMTESTHYDRA) $(ROMTEST) $(OBJCOPY) $(HEADLESSELF)

# Validate both generated sheets, including shiny data no longer consumed by INCBIN.
SURF_PIC_ALIAS_TEST := tools/surfable/tests/test_surfable_pokemon_pic_aliases.py
SURF_PIC_ALIAS_MANIFEST := src/data/object_events/surfable/surfable_pokemon_pic_aliases.h
SURF_PIC_ALIAS_ASSETS := $(shell python3 $(SURF_PIC_ALIAS_TEST) --list-assets)
.PHONY: surfable-pokemon-pixel-alias-test
$(SURF_PIC_ALIAS_ASSETS): | tools/gbagfx
surfable-pokemon-pixel-alias-test: $(SURF_PIC_ALIAS_TEST) $(SURF_PIC_ALIAS_MANIFEST) $(SURF_PIC_ALIAS_ASSETS)
	PYTHONDONTWRITEBYTECODE=1 python3 $(SURF_PIC_ALIAS_TEST)
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/surfable/tests -p 'test_*.py' -q

ifeq ($(BUILD_NAME),wayfarer)
check: surfable-pokemon-pixel-alias-test
# Order-only keeps the linker script as $< and avoids forcing an unchanged relink.
$(ELF) $(TESTELF): | surfable-pokemon-pixel-alias-test
endif

.PHONY: notable-trainers-audit
notable-trainers-audit:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/notable_trainers -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 tools/notable_trainers/generate.py --check
	PYTHONDONTWRITEBYTECODE=1 python3 tools/notable_trainers/evolution.py --check

ifeq ($(BUILD_NAME),wayfarer)
check: notable-trainers-audit notable-haunts-audit notable-haunts-test
check: wayfarer-world-test wayfarer-world-report-test
$(ELF) $(TESTELF): | notable-trainers-audit notable-haunts-audit
endif

# Other rules
rom: $(ROM)
ifeq ($(BUILD_NAME),wayfarer)
$(ELF): wayfarer-hoenn-content-audit wayfarer-hoenn-entry-audit wayfarer-sevii-port-audit trainer-party-scaling-audit world-items-audit world-trainers-audit wayfarer-phone-texts-audit
endif
ifeq ($(RELEASE),1)
rom: $(ROM_REPORT)
endif
ifneq (,$(RAM_REPORT_BUILD))
rom: $(RAM_REPORT)
endif
ifeq ($(COMPARE),1)
	@$(SHA1) rom.sha1
endif

syms: $(SYM)

clean: tidy clean-tools clean-check-tools clean-generated clean-assets
	@$(MAKE) clean -C libagbsyscall

clean-assets:
	rm -f $(MID_SUBDIR)/*.s
	rm -f $(DATA_ASM_SUBDIR)/layouts/layouts.inc $(DATA_ASM_SUBDIR)/layouts/layouts_table.inc
	rm -f $(DATA_ASM_SUBDIR)/maps/connections.inc $(DATA_ASM_SUBDIR)/maps/events.inc $(DATA_ASM_SUBDIR)/maps/groups.inc $(DATA_ASM_SUBDIR)/maps/headers.inc $(DATA_SRC_SUBDIR)/map_group_count.h
	rm -f .map_version .map_version.* .map_layout_storage.* .map_layout_source_revision.*
	find sound -iname '*.bin' -exec rm {} +
	find . \( -iname '*.1bpp' -o -iname '*.4bpp' -o -iname '*.8bpp' -o -iname '*.gbapal' -o -iname '*.lz' -o -iname '*.smol' -o -iname '*.fastSmol' -o -iname '*.smolTM' -o -iname '*.rl' -o -iname '*.latfont' -o -iname '*.hwjpnfont' -o -iname '*.fwjpnfont' \) -exec rm {} +
	find $(DATA_ASM_SUBDIR)/maps \( -iname 'connections.inc' -o -iname 'events.inc' -o -iname 'header.inc' \) -exec rm {} +

tidy: tidymodern tidycheck tidye2e tidydebug tidyrelease

tidymodern:
	rm -f poke*.gba poke*.elf poke*.map poke*-size.json poke*-ram.json
	rm -rf $(OBJ_DIR_NAME)

tidycheck:
	rm -f $(TESTELF) $(HEADLESSELF) $(TESTMAP) $(TEST_RAM_REPORT)
	rm -rf $(OBJ_DIR_NAME_TEST)

tidye2e:
	rm -f $(E2E_ROM) $(E2E_ROM:.gba=.elf) $(E2E_ROM:.gba=.map) $(E2E_SYM) $(E2E_ROM:.gba=-ram.json)
	rm -rf $(OBJ_DIR_NAME_E2E)

tidydebug:
	rm -rf $(OBJ_DIR_NAME_DEBUG)

tidyrelease:
ifeq ($(RELEASE),1)
	rm -f $(ROM_NAME) $(ELF_NAME) $(MAP_NAME) $(ROM_REPORT) $(RAM_REPORT)
else # Manually remove the release files on clean/tidy
	rm -f $(FILE_NAME)-release.gba $(FILE_NAME)-release.elf $(FILE_NAME)-release.map $(FILE_NAME)-release-size.json $(FILE_NAME)-release-ram.json
endif
	rm -rf $(OBJ_DIR_NAME_RELEASE)

# Other rules
include graphics_file_rules.mk
include map_data_rules.mk
include wayfarer_world_rules.mk
include notable_haunts_rules.mk
include spritesheet_rules.mk
include json_data_rules.mk
include audio_rules.mk
include trainer_rules.mk

# poryscript
#AUTO_GEN_TARGETS += $(patsubst %.pory,%.inc,$(shell find data/ -type f -name '*.pory'))
# NOTE: Tools must have been built prior (FIXME)
# so you can't really call this rule directly
generated: $(AUTO_GEN_TARGETS)
	@: # Silence the "Nothing to be done for `generated'" message, which some people were confusing for an error.


%.s:   ;
%.png: ;
%.pal: ;
%.wav: ;
# poryscript
#%.pory: ;

%.1bpp:     %.png  ; $(GFX) $< $@
%.4bpp:     %.png  ; $(GFX) $< $@
%.8bpp:     %.png  ; $(GFX) $< $@
%.gbapal:   %.pal  ; $(GFX) $< $@
%.gbapal:   %.png  ; $(GFX) $< $@
%.lz:       %      ; $(GFX) $< $@
%.smolTM:   %      ; $(SMOLTM) $< $@
%.fastSmol: %      ; $(SMOL) -w $< $@ false false false
%.smol:     %      ; $(SMOL) -w $< $@
%.rl:       %      ; $(GFX) $< $@

# poryscript
#data/%.inc: data/%.pory; $(SCRIPT) -i $< -o $@ -fc tools/poryscript/font_config.json -cc tools/poryscript/command_config.json

clean-teachables_intermediates:
	rm -f $(DATA_SRC_SUBDIR)/tutor_moves.h
	rm -f $(DATA_SRC_SUBDIR)/pokemon/teachable_learnsets.h
	@rm -Rf $(LEARNSET_HELPERS_BUILD_DIR)
	@echo "rm -Rf <LEARNSET_HELPERS_BUILD_DIR>"

clean-generated: clean-teachables_intermediates
	@rm -f $(AUTO_GEN_TARGETS)
	@echo "rm -f <AUTO_GEN_TARGETS>"

clean-teachables: clean-teachables_intermediates
	rm -f $(ALL_LEARNABLES_JSON)
	@touch $(C_SUBDIR)/pokemon.c

$(C_BUILDDIR)/librfu_intr.o: CFLAGS := -mthumb-interwork -O2 -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fno-toplevel-reorder -Wno-pointer-to-int-cast
$(C_BUILDDIR)/berry_crush.o: override CFLAGS += -Wno-address-of-packed-member
ifeq ($(RELEASE),1)
# Favor ROM size for the trainer-only controllers while retaining engine -O2.
$(C_BUILDDIR)/trainer_only_encounter.o $(C_BUILDDIR)/battle_controller_trainer_only.o: Makefile
$(C_BUILDDIR)/trainer_only_encounter.o $(C_BUILDDIR)/battle_controller_trainer_only.o: override CFLAGS += -Os
endif
$(C_BUILDDIR)/agb_flash.o: override CFLAGS += -fno-toplevel-reorder
# Annoyingly we can't turn this on just for src/data/trainers.h
$(C_BUILDDIR)/data.o: CFLAGS += -fno-show-column -fno-diagnostics-show-caret

# Needed for parity with pret
$(C_BUILDDIR)/graphics.o: override CFLAGS += -Wno-missing-braces

# Keep the large reportable data owners as ordinary ELF objects in release
# builds. LTO otherwise folds their read-only data into anonymous ltrans
# objects, which makes deterministic ROM category accounting impossible.
$(C_BUILDDIR)/data.o $(C_BUILDDIR)/graphics.o $(C_BUILDDIR)/tilesets.o $(C_BUILDDIR)/wild_encounter.o: override CFLAGS := $(filter-out -flto=auto -fno-fat-lto-objects,$(CFLAGS))

# Dependency rules (for the *.c & *.s sources to .o files)
# Have to be explicit or else missing files won't be reported.
$(C_BUILDDIR)/move_relearner.o: $(C_SUBDIR)/move_relearner.c $(DATA_SRC_SUBDIR)/tutor_moves.h
$(C_BUILDDIR)/pokemon.o: $(C_SUBDIR)/pokemon.c $(DATA_SRC_SUBDIR)/pokemon/teachable_learnsets.h

# As a side effect, they're evaluated immediately instead of when the rule is invoked.
# It doesn't look like $(shell) can be deferred so there might not be a better way (Icedude_907: there is soon).

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.c
ifneq ($(KEEP_TEMPS),1)
	@echo "$(CC1) <flags> -o $@ $<"
	@$(CPP) $(CPPFLAGS) $< | $(PREPROC) -i $< charmap.txt | $(CC1) $(CFLAGS) -o - - | cat - <(echo -e ".text\n\t.align\t2, 0") | $(AS) $(ASFLAGS) -o $@ -
else
	@$(CPP) $(CPPFLAGS) $< -o $(C_BUILDDIR)/$*.i
	@$(PREPROC) $(C_BUILDDIR)/$*.i charmap.txt | $(CC1) $(CFLAGS) -o $(C_BUILDDIR)/$*.s
	@echo -e ".text\n\t.align\t2, 0\n" >> $(C_BUILDDIR)/$*.s
	$(AS) $(ASFLAGS) -o $@ $(C_BUILDDIR)/$*.s
endif

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.c
	$(SCANINC) -M $@ $(INCLUDE_SCANINC_ARGS) -I tools/agbcc/include $<

ifneq ($(NODEP),1)
-include $(ALL_TUTORS_JSON), $(ALL_TEACHING_TYPES_JSON),
-include $(addprefix $(OBJ_DIR)/,$(C_SRCS:.c=.d))
endif

ifeq ($(TEST),1)
$(TEST_BUILDDIR)/%.o: $(TEST_SUBDIR)/%.c
	@echo "$(CC1) <flags> -o $@ $<"
	@$(CPP) $(CPPFLAGS) $< | $(PREPROC) -i $< charmap.txt | $(CC1) $(CFLAGS) -o - - | cat - <(echo -e ".text\n\t.align\t2, 0") | $(AS) $(ASFLAGS) -o $@ -

$(TEST_BUILDDIR)/%.d: $(TEST_SUBDIR)/%.c
	$(SCANINC) -M $@ $(INCLUDE_SCANINC_ARGS) -I tools/agbcc/include $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(TEST_SRCS:.c=.d))
endif
endif

$(ASM_BUILDDIR)/%.o: $(ASM_SUBDIR)/%.s
	$(AS) $(ASFLAGS) -o $@ $<

$(ASM_BUILDDIR)/%.d: $(ASM_SUBDIR)/%.s
	$(SCANINC) -M $@ $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(ASM_SRCS:.s=.d))
endif

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.s
	$(PREPROC) $< charmap.txt | $(CPP) $(CPPFLAGS) $(INCLUDE_SCANINC_ARGS) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.s
	$(SCANINC) -M $@ $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(C_ASM_SRCS:.s=.d))
endif

$(DATA_ASM_BUILDDIR)/%.o: $(DATA_ASM_SUBDIR)/%.s
	$(PREPROC) -s $< charmap.txt | $(CPP) $(CPPFLAGS) $(INCLUDE_SCANINC_ARGS) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@

$(DATA_ASM_BUILDDIR)/%.d: $(DATA_ASM_SUBDIR)/%.s
	$(SCANINC) -M $@ $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(DATA_ASM_SRCS:.s=.d))
endif

$(GBS_BUILDDIR)/%.o: $(GBS_SUBDIR)/%.s
	$(AS) $(ASFLAGS) -I sound -o $@ $<

$(OBJ_DIR)/sym_bss.ld: sym_bss.txt
	$(RAMSCRGEN) .bss $< ENGLISH > $@

$(OBJ_DIR)/sym_common.ld: sym_common.txt $(C_OBJS) $(wildcard common_syms/*.txt)
	$(RAMSCRGEN) COMMON $< ENGLISH -c $(C_BUILDDIR),common_syms > $@

$(OBJ_DIR)/sym_ewram.ld: sym_ewram.txt
	$(RAMSCRGEN) ewram_data $< ENGLISH > $@

TEACHABLE_DEPS := $(ALL_LEARNABLES_JSON) $(INCLUDE_DIRS)/constants/tms_hms.h $(INCLUDE_DIRS)/config/pokemon.h $(DATA_SRC_SUBDIR)/pokemon/special_movesets.json $(LEARNSET_HELPERS_DIR)/make_teachables.py

$(LEARNSET_HELPERS_BUILD_DIR):
	@mkdir -p $@

# This stamp is an input to generated headers and scaninc dependency files.
# A FORCE prerequisite made it perpetually newer even when the version text had
# not changed, so trainerproc rewrote trainers.h and Make restarted its include
# scan indefinitely. Product-specific stamps preserve the needed switch signal
# without refreshing an unchanged build graph.
$(LEARNSET_HELPERS_BUILD_VERSION): | $(LEARNSET_HELPERS_BUILD_DIR)
	@rm -f $(filter-out $@,$(LEARNSET_HELPERS_BUILD_VERSIONS))
	@echo "$(GAME_VERSION)" > $@

$(ALL_LEARNABLES_JSON):  | $(wildcard $(LEARNSET_HELPERS_DATA_DIR)/*.json)
	python3 $(LEARNSET_HELPERS_DIR)/make_learnables.py $(LEARNSET_HELPERS_DATA_DIR) $@

$(ALL_TUTORS_JSON): $(shell find data/ -type f -name '*.inc')  $(LEARNSET_HELPERS_DIR)/make_tutors.py | $(LEARNSET_HELPERS_BUILD_DIR)
	python3 $(LEARNSET_HELPERS_DIR)/make_tutors.py $@

$(ALL_TEACHING_TYPES_JSON): $(wildcard $(DATA_SRC_SUBDIR)/pokemon/species_info/*_families.h)  $(LEARNSET_HELPERS_DIR)/make_teaching_types.py | $(LEARNSET_HELPERS_BUILD_DIR)
	python3 $(LEARNSET_HELPERS_DIR)/make_teaching_types.py $@

$(DATA_SRC_SUBDIR)/pokemon/teachable_learnsets.h: $(TEACHABLE_DEPS) $(LEARNSET_HELPERS_BUILD_VERSION) | $(ALL_TUTORS_JSON) $(ALL_TEACHING_TYPES_JSON)
	python3 $(LEARNSET_HELPERS_DIR)/make_teachables.py --build $(GAME_VERSION) $(LEARNSET_HELPERS_BUILD_DIR)

$(DATA_SRC_SUBDIR)/tutor_moves.h: $(DATA_SRC_SUBDIR)/pokemon/special_movesets.json | $(ALL_TUTORS_JSON)
	python3 $(LEARNSET_HELPERS_DIR)/make_teachables.py  --tutors $(LEARNSET_HELPERS_BUILD_DIR)

# Linker script
LD_SCRIPT := ld_script_modern.ld

# Final rules

libagbsyscall:
	@$(MAKE) -C libagbsyscall TOOLCHAIN=$(TOOLCHAIN) MODERN=1

# Enable LTO LDFLAGS if set
ifneq ($(LTO),0)
LDFLAGS := -march=armv4t -mabi=apcs-gnu -mcpu=arm7tdmi -Xlinker -Map=../../$(MAP) -Xlinker --print-memory-usage -Xassembler -meabi=5 -Xassembler -march=armv4t -Xassembler -mcpu=arm7tdmi -Xlinker --gc-sections
LDFLAGS += -Xlinker -flto=auto
$(ELF): $(LD_SCRIPT) $(OBJS) libagbsyscall
	@echo "cd $(OBJ_DIR) && $(ARMCC) $(LDFLAGS) -T ../../$< -o ../../$@ <objs> <libs>"
	+@cd $(OBJ_DIR) && $(ARMCC) $(LDFLAGS) -T ../../$< -o ../../$@ $(OBJS_REL) $(LIB)
	$(FIX) $@ -t"$(TITLE)" -c$(GAME_CODE) -m$(MAKER_CODE) -r$(REVISION) --silent
else
# Output .map file, memory usage readout and gc sections to clean-up unused data
LDFLAGS = -Map ../../$(MAP) --print-memory-usage --gc-sections
$(ELF): $(LD_SCRIPT) $(OBJS) libagbsyscall
	@cd $(OBJ_DIR) && $(LD) $(LDFLAGS) -T ../../$<  -o ../../$@ $(OBJS_REL) $(LIB) | cat
	@echo "cd $(OBJ_DIR) && $(LD) $(LDFLAGS) -T ../../$< -o ../../$@ <objs> <libs> | cat"
	$(FIX) $@ -t"$(TITLE)" -c$(GAME_CODE) -m$(MAKER_CODE) -r$(REVISION) --silent
endif

# Builds the rom from the elf file
$(ROM): $(ELF)
	$(OBJCOPY) -O binary $< $@
	$(FIX) $@ -p --silent

$(ROM_REPORT): $(ELF) tools/rom_report/rom_report.py $(ROM_REPORT_BASELINE_DEP)
	PYTHONDONTWRITEBYTECODE=1 python3 tools/rom_report/rom_report.py --symbols $(MAP) --build $(BUILD_NAME) $(if $(filter 1,$(RELEASE)),--release) $(ROM_REPORT_BASELINE_ARGS) --output $@

# Fails the build when RAM use breaks tools/ram_report/ram_budget.json.
$(RAM_REPORT): $(ELF) $(RAM_REPORT_DEPS)
	PYTHONDONTWRITEBYTECODE=1 python3 tools/ram_report/ram_report.py --map $(MAP) --build $(RAM_REPORT_BUILD) --output $@

$(TEST_RAM_REPORT): $(TESTELF) $(RAM_REPORT_DEPS)
	PYTHONDONTWRITEBYTECODE=1 python3 tools/ram_report/ram_report.py --map $(TESTMAP) --build test --output $@

emerald: all
firered: all
leafgreen: all
hns: all
wayfarer: all

legacy-multiboot-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/legacy_multiboot -p 'test_*.py' -q

johto-story-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/johto_story -p 'test_*.py' -q

wayfarer-origin-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/wayfarer_origin -p 'test_*.py' -q

league-circuit-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/league_circuit -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/wayfarer_league_tiers -p 'test_*.py' -q

.PHONY: e2e e2e-inner
e2e:
	+$(MAKE) BUILD=wayfarer E2E=1 e2e-inner

e2e-inner: $(E2E_ROM) $(E2E_SYM)
ifneq (,$(RAM_REPORT_BUILD))
e2e-inner: $(RAM_REPORT)
endif

emerald-traversal-static-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(TOOLS_DIR)/mapjson/tests -p 'test_emerald_traversal.py' -q

wild-encounter-scaling-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(WILD_ENCOUNTERS_TOOL_DIR)/tests -p 'test_*.py' -q

.PHONY: native-hm-windows-test
summary-screen-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/summary_screen -p 'test_*.py' -q

native-hm-windows-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(LEARNSET_HELPERS_DIR) -p 'test_native_hm_windows.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(WILD_ENCOUNTERS_TOOL_DIR)/tests -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 test/data/generate_native_hm_catch_windows.py --check
	PYTHONDONTWRITEBYTECODE=1 python3 test/extract_native_hm_coverage_fixtures.py --check
	PYTHONDONTWRITEBYTECODE=1 python3 test/extract_wild_encounter_v2_fixtures.py --check

.PHONY: trainer-party-scaling-generate trainer-party-scaling-test trainer-party-scaling-audit
# tools/trainer_scaling/reach.py resolves the map of every ORDINARY Trainer from the Wayfarer map version's mapjson
# outputs and scripts, so it only runs (and its tests only look at real maps) on that version.
ifeq ($(MAP_VERSION),wayfarer)
TRAINER_REACH_INPUTS := $(MAPS_DIR)/groups.inc $(INCLUDECONSTS_OUTDIR)/map_groups.h $(MAP_EVENTS) $(MAP_HEADERS) $(MAP_VERSION_STAMP)
trainer-party-scaling-generate trainer-party-scaling-audit trainer-party-scaling-test: $(TRAINER_REACH_INPUTS)
trainer-party-scaling-test: TRAINER_REACH_REQUIRE_MAPS := 1
endif

trainer-party-scaling-generate:
	PYTHONDONTWRITEBYTECODE=1 python3 tools/trainer_scaling/generate.py
	PYTHONDONTWRITEBYTECODE=1 python3 tools/trainer_scaling/league.py
ifeq ($(MAP_VERSION),wayfarer)
	PYTHONDONTWRITEBYTECODE=1 python3 tools/trainer_scaling/reach.py
endif

trainer-party-scaling-test:
	TRAINER_REACH_REQUIRE_MAPS=$(TRAINER_REACH_REQUIRE_MAPS) PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/trainer_scaling -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/trainer_scaling/tests -p 'test_*.py' -q

trainer-party-scaling-audit:
	PYTHONDONTWRITEBYTECODE=1 python3 tools/trainer_scaling/generate.py --check
	PYTHONDONTWRITEBYTECODE=1 python3 tools/trainer_scaling/league.py --check
	PYTHONDONTWRITEBYTECODE=1 python3 tools/trainer_scaling/final_stage.py --check
ifeq ($(MAP_VERSION),wayfarer)
	PYTHONDONTWRITEBYTECODE=1 python3 tools/trainer_scaling/reach.py --check
endif

.PHONY: world-items-generate world-items-test world-items-audit world-trainers-generate world-trainers-test world-trainers-audit
# tools/wayfarer_item_slots reads the Wayfarer map version's mapjson outputs and scripts, so it only exists on that version.
ifeq ($(MAP_VERSION),wayfarer)
WORLD_ITEMS_INPUTS := $(MAPS_DIR)/groups.inc $(INCLUDECONSTS_OUTDIR)/map_groups.h $(MAP_EVENTS) $(MAP_HEADERS) $(MAP_VERSION_STAMP)
world-items-generate world-items-audit world-items-test: $(WORLD_ITEMS_INPUTS)
world-items-test: WORLD_ITEMS_REQUIRE_MAPS := 1

world-items-generate:
	PYTHONDONTWRITEBYTECODE=1 python3 tools/wayfarer_item_slots/generate.py

world-items-audit:
	PYTHONDONTWRITEBYTECODE=1 python3 tools/wayfarer_item_slots/generate.py --check
else
world-items-generate world-items-audit:
	@echo "world items need MAP_VERSION=wayfarer"
endif

world-items-test:
	WORLD_ITEMS_REQUIRE_MAPS=$(WORLD_ITEMS_REQUIRE_MAPS) PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/wayfarer_item_slots -p 'test_*.py' -q

.PHONY: world-trainers-generate world-trainers-test world-trainers-audit
# tools/wayfarer_trainer_slots reads the Wayfarer map version's mapjson outputs and scripts, and the trainer scaling
# classification, so it only exists on that version.
ifeq ($(MAP_VERSION),wayfarer)
WORLD_TRAINERS_INPUTS := $(MAPS_DIR)/groups.inc $(INCLUDECONSTS_OUTDIR)/map_groups.h $(MAP_EVENTS) $(MAP_HEADERS) $(MAP_VERSION_STAMP)
world-trainers-generate world-trainers-audit world-trainers-test: $(WORLD_TRAINERS_INPUTS)
world-trainers-test: WORLD_TRAINERS_REQUIRE_MAPS := 1

world-trainers-generate:
	PYTHONDONTWRITEBYTECODE=1 python3 tools/wayfarer_trainer_slots/generate.py

world-trainers-audit:
	PYTHONDONTWRITEBYTECODE=1 python3 tools/wayfarer_trainer_slots/generate.py --check
else
world-trainers-generate world-trainers-audit:
	@echo "world trainers need MAP_VERSION=wayfarer"
endif

world-trainers-test:
	WORLD_TRAINERS_REQUIRE_MAPS=$(WORLD_TRAINERS_REQUIRE_MAPS) PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/wayfarer_trainer_slots -p 'test_*.py' -q

# Every phone contact has its call texts, every Battle and FoundItem text names today's place, and every line fits the call
# window (tools/wayfarer_phone_texts). The ROM waits for the audit, so a contact without texts fails the build.
.PHONY: wayfarer-phone-texts-test wayfarer-phone-texts-audit
wayfarer-phone-texts-audit:
	PYTHONDONTWRITEBYTECODE=1 python3 tools/wayfarer_phone_texts/audit.py

wayfarer-phone-texts-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/wayfarer_phone_texts -p 'test_*.py' -q

frlg-traversal-static-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/traversal/tests -p 'test_frlg_*.py' -q

hns-traversal-static-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/traversal/tests -p 'test_hns_*.py' -q

rom-report-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/rom_report/tests -p 'test_*.py' -q

ram-report-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/ram_report/tests -p 'test_*.py' -q

.PHONY: wild-encounters-v2-check wild-encounters-v2-hm-audit
wild-encounters-v2-check: $(WILD_ENCOUNTERS_V2_CHECK_STAMP)

# Slow (about a minute): replays the native HM catch windows over every v2 table. Writes audit_*.json beside roster_v2.json in tools/wild_encounters/v2/hm_data.
wild-encounters-v2-hm-audit:
	PYTHONDONTWRITEBYTECODE=1 python3 $(WILD_ENCOUNTERS_TOOL_DIR)/v2/hm_audit.py scenarios
	PYTHONDONTWRITEBYTECODE=1 python3 $(WILD_ENCOUNTERS_TOOL_DIR)/v2/hm_audit.py regional

WAYFARER_HOENN_SCRIPT_SOURCES := $(shell find data src -type f \( -name '*.inc' -o -name '*.s' \))
WAYFARER_HOENN_CONTENT_DEPS := $(WAYFARER_HOENN_CONTENT_TOOL_DIR)/generate.py $(WAYFARER_HOENN_CONTENT_TOOL_DIR)/classification.json $(MAPS_DIR)/map_groups.json $(MAP_JSONS) $(WAYFARER_HOENN_SCRIPT_SOURCES) $(LAYOUTS_DIR)/layouts.json $(wildcard $(LAYOUTS_DIR)/*/*.bin) $(DATA_SRC_SUBDIR)/heal_locations.json $(DATA_SRC_SUBDIR)/wild_encounters.json $(DATA_SRC_SUBDIR)/wild_encounters.h $(INCLUDE_DIRS)/tilesets.h $(DATA_SRC_SUBDIR)/tilesets/headers.h $(wildcard $(INCLUDE_DIRS)/constants/opponents*.h) $(DATA_SRC_SUBDIR)/trainers.party $(C_SUBDIR)/region_map.c $(WAYFARER_HOENN_SOURCE_CONSTANTS) $(WAYFARER_ENGINE_SOURCE_CONSTANTS)

$(WAYFARER_HOENN_CONTENT_MANIFEST): $(WAYFARER_HOENN_CONTENT_DEPS)
	PYTHONDONTWRITEBYTECODE=1 python3 $(WAYFARER_HOENN_CONTENT_TOOL_DIR)/generate.py --output $@

wayfarer-hoenn-content-test: $(WAYFARER_HOENN_SOURCE_CONSTANTS) $(WAYFARER_ENGINE_SOURCE_CONSTANTS)
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(WAYFARER_HOENN_CONTENT_TOOL_DIR) -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest tools/learnset_helpers/test_make_teachables.py -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/wayfarer_source_constants -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/wayfarer_regional_campaign -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest tools/mapjson/tests/test_wayfarer_steven_dive_reward.py -q

wayfarer-hoenn-content-audit: wayfarer-hoenn-content-test $(WAYFARER_HOENN_CONTENT_DEPS)
	PYTHONDONTWRITEBYTECODE=1 python3 $(WAYFARER_HOENN_CONTENT_TOOL_DIR)/generate.py --output $(WAYFARER_HOENN_CONTENT_MANIFEST)

WAYFARER_HOENN_ENTRY_DEPS := $(WAYFARER_HOENN_ENTRY_TOOL_DIR)/generate.py $(WAYFARER_HOENN_SOURCE_CONSTANTS) $(WAYFARER_ENGINE_SOURCE_CONSTANTS) $(MAPS_DIR)/SlateportCity_Harbor/map.json $(MAPS_DIR)/LilycoveCity_Harbor/map.json $(LAYOUTS_DIR)/layouts.json $(LAYOUTS_DIR)/Harbor/map.bin $(DATA_SRC_SUBDIR)/heal_locations.json $(MAPS_DIR)/VermilionCity_PortInside_hns/scripts.inc $(MAPS_DIR)/OlivineCity_PortInside_hns/scripts.inc $(MAPS_DIR)/SlateportCity_Harbor/scripts.inc $(MAPS_DIR)/LilycoveCity_Harbor/scripts.inc $(DATA_ASM_SUBDIR)/event_scripts.s $(DATA_ASM_SUBDIR)/scripts/new_game.inc $(DATA_ASM_SUBDIR)/scripts/players_house.inc $(DATA_ASM_SUBDIR)/scripts/wayfarer_hoenn_entry.inc $(C_SUBDIR)/data/script_menu.h $(C_SUBDIR)/wayfarer_persistence.c $(C_SUBDIR)/wayfarer_origin.c $(C_SUBDIR)/wayfarer_sevii_ferry.c $(wildcard $(MAPS_DIR)/*/map.json) $(wildcard $(MAPS_DIR)/*/scripts.inc)

wayfarer-hoenn-entry-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(WAYFARER_HOENN_ENTRY_TOOL_DIR) -p 'test_*.py' -q

$(WAYFARER_HOENN_ENTRY_AUDIT): $(WAYFARER_HOENN_ENTRY_DEPS)
	PYTHONDONTWRITEBYTECODE=1 python3 $(WAYFARER_HOENN_ENTRY_TOOL_DIR)/generate.py --output $@

wayfarer-hoenn-entry-audit: wayfarer-hoenn-entry-test $(WAYFARER_HOENN_ENTRY_AUDIT)

WAYFARER_SEVII_PORT_DEPS := $(WAYFARER_SEVII_PORT_TOOL_DIR)/audit.py $(DATA_SRC_SUBDIR)/wayfarer_sevii_maps.json $(DATA_SRC_SUBDIR)/wayfarer_sevii_wild_encounters.json $(WAYFARER_SEVII_PORT_TOOL_DIR)/event_island_baseline.json $(WAYFARER_SEVII_SCRIPT_TOOL) $(WAYFARER_SEVII_EVENT_SCRIPTS) $(MAPS_DIR)/map_groups.json $(MAP_JSONS) $(LAYOUTS_DIR)/layouts.json $(wildcard $(LAYOUTS_DIR)/*/*.bin)

wayfarer-sevii-port-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(TOOLS_DIR)/mapjson/tests -p 'test_wayfarer_catalog.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(TOOLS_DIR)/wayfarer_sevii_scripts -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(WAYFARER_SEVII_PORT_TOOL_DIR)/tests -p 'test_*.py' -q

$(WAYFARER_SEVII_PORT_AUDIT): $(WAYFARER_SEVII_PORT_DEPS)
	PYTHONDONTWRITEBYTECODE=1 python3 $(WAYFARER_SEVII_PORT_TOOL_DIR)/audit.py --root . --output $@

wayfarer-sevii-port-audit: wayfarer-sevii-port-test $(WAYFARER_SEVII_PORT_AUDIT)

WAYFARER_SINNOH_PORT_TOOL_DIR := $(TOOLS_DIR)/wayfarer_sinnoh_port

.PHONY: map-layout-storage-test map-layout-storage-audit wayfarer-sinnoh-port-audit
map-layout-storage-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/map_layout_storage -p 'test_*.py' -q

map-layout-storage-audit: map-layout-storage-test $(DATA_ASM_BUILDDIR)/maps.o
	PYTHONDONTWRITEBYTECODE=1 python3 tools/map_layout_storage/audit.py --root . --object $(DATA_ASM_BUILDDIR)/maps.o --nm $(PREFIX)nm

wayfarer-sinnoh-port-audit:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s $(WAYFARER_SINNOH_PORT_TOOL_DIR)/tests -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 $(WAYFARER_SINNOH_PORT_TOOL_DIR)/audit.py --root .

.PHONY: wayfarer-sevii-content-test wayfarer-sevii-content-audit
wayfarer-sevii-content-test:
	PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/wayfarer_sevii_content/tests -p 'test_*.py' -q

# Always validate the declared source closure; a timestamp-only report can hide
# drift in a newly added owner module or one of its external dependencies.
wayfarer-sevii-content-audit: wayfarer-sevii-content-test
	PYTHONDONTWRITEBYTECODE=1 python3 tools/wayfarer_sevii_content/audit.py --root . --output $(BUILD_DIR)/wayfarer-sevii-content-audit.json

ifeq ($(BUILD_NAME),wayfarer)
check: wayfarer-sevii-content-audit
endif

# Every enabled species is obtainable or dexNotRequired (.product/specs/home-pokedex-lists.md, "Obtainability").
# Reads the compiled Wayfarer map list, so it needs the mapjson outputs.
.PHONY: wayfarer-pokedex-audit
wayfarer-pokedex-audit: $(MAPS_DIR)/groups.inc $(INCLUDECONSTS_OUTDIR)/map_groups.h
	PYTHONDONTWRITEBYTECODE=1 python3 -I -m unittest discover -s tools/wayfarer_pokedex -p 'test_*.py' -q
	PYTHONDONTWRITEBYTECODE=1 python3 -I tools/wayfarer_pokedex/obtainability.py --check

ifeq ($(BUILD_NAME),wayfarer)
check: wayfarer-pokedex-audit
endif

# Symbol file (`make syms`)
$(SYM): $(ELF)
	$(OBJDUMP) -t $< | sort -u | grep -E "^0[2389]" | $(PERL) -p -e 's/^(\w{8}) (\w).{6} \S+\t(\w{8}) (\S+)$$/\1 \2 \3 \4/g' > $@
ifeq ($(BUILD_NAME),wayfarer)
	PYTHONDONTWRITEBYTECODE=1 python3 $(SURF_PIC_ALIAS_TEST) --symbols $@
endif
ifeq ($(BUILD_NAME),wayfarer)
$(SYM): $(SURF_PIC_ALIAS_TEST) $(SURF_PIC_ALIAS_MANIFEST)
endif
