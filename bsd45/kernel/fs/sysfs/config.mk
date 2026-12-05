# config.mk - kernel/fs/sysfs
#
# kbuild-style per-directory config.  sysfs is the writable FFS (UFS1)
# filesystem: read/write/create/remove/mkdir/rmdir/truncate/rename.
MAKEFILE_DIR_sysfs_mk := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
sysfs_OBJ_DIR = $(patsubst ${MAKEFILE_DIR_project_mk}%,${OBJ_DIR}/%,$(MAKEFILE_DIR_sysfs_mk))
$(shell mkdir -p ${sysfs_OBJ_DIR})

CPPFLAGS := $(CPPFLAGS) -I$(MAKEFILE_DIR_sysfs_mk)

sysfs_CSRCS := sysfs.c
sysfs_COBJS := $(patsubst %.c,$(sysfs_OBJ_DIR)/%.o,$(sysfs_CSRCS))
sysfs_ASMSRC :=
sysfs_ASMOBJS :=
sysfs_OBJS := $(sysfs_COBJS) $(sysfs_ASMOBJS)

$(sysfs_COBJS):$(OBJ_DIR)/%.o:%.c
	@echo ---------------------[build $<]----------------------------------
	$(CC) $(CFLAGS) -c $(CPPFLAGS) $< -o $@

clean::
