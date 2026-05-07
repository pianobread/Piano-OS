.RECIPEPREFIX = >

#___________ configs _____________

LIBS_DIR    ?= ../libs

EFI_LIB_DIR  = $(LIBS_DIR)/efi_lib

BUILD_DIR   ?= ../build/bootloader/

BIN_DIR     ?= ../bin/

BOOT_SRC    ?= bootloader.c

SIGN_FLAG   ?= 0

#_________ compiler _________

CC = x86_64-w64-mingw32-gcc
CFLAGS = -fshort-wchar\
        -mno-red-zone\
		-ffreestanding\
		-fno-stack-protector\
		-Wall\
		-Wextra\
		-I$(EFI_LIB_DIR)

#___________ linker _____________

LD = x86_64-w64-mingw32-ld
LDFLAGS = \
	--nostdlib\
	--entry=uefi_main\
	--subsystem 10

# 	--nodefaultlibs							# both were in the command before when everything was in one command
# 	--nostartfiles 



#____ main ____

EFI_LIB_SRC = $(shell find $(EFI_LIB_DIR) -name "*.c" )

SRC_CFILES  = $(EFI_LIB_SRC)  $(BOOT_SRC) 

OBJECTS     = $(SRC_CFILES:%.c=$(BUILD_DIR)/%.o) 					   		# $(SRC_CFILES:.c=.o) replaces .c with .o for files in the source list

BOOT_OUTPUT = $(BIN_DIR)/$(BOOT_SRC:.c=.efi)

SIGNED_BOOT = $(BIN_DIR)/BOOTX64.efi

#_____________ RECEPIES ____________

# bootloader
$(BOOT_OUTPUT) : $(OBJECTS) | $(BIN_DIR)

> @$(LD) $(LDFLAGS) -o $@ $^                   								#  $@ = BOOT_OUTPUT    $^ = OBJECTS
> @echo "linked $@"

# objects
$(BUILD_DIR)/%.o : %.c

> @echo "$(EFI_LIB_DIR)"
> @mkdir -p $(dir $@)
> @echo "compiling $<"
> @$(CC) $(CFLAGS) -c $< -o $@												#  $< = SRC_CFILES	   $@ = build/OBJECTS


# folders
$(BUILD_DIR):
> @mkdir -p $(BUILD_DIR)

$(BIN_DIR):
> @mkdir -p $(BIN_DIR)

# signed bootlader
$(SIGNED_BOOT): $(BOOT_OUTPUT)
> @echo "_____________  Signing ____________" 			#this should make that visible sction with how much warnings gcc shows
> sudo efi-sign --replace $< --out-dir $(BIN_DIR)


#___________ PHONY ____________

.PHONY : all clean

all_target = $(BOOT_OUTPUT)

ifeq ($(SIGN_FLAG),1)
all_target += $(SIGNED_BOOT)
endif

all    : $(all_target)

clean  : 
> @echo $(OBJECTS) $(BOOT_OUTPUT)
> rm -f $(OBJECTS)
> rm -f $(BOOT_OUTPUT)

# after alot of hours of trying and reading about make i would call this a success