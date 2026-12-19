
WKS_FILE_DEPENDS:remove = "tezi-metadata virtual/dtb"

OSTREE_KERNEL_ARGS:sota:append:intel-corei7-64 = "console=ttyS0,115200 root=LABEL=otaroot rootfstype=ext4 quiet logo.nologo vt.global_cursor_default=0 plymouth.ignore-serial-consoles splash fbcon=map:10 "

XENOMAI_KERNEL_ARGS = "audit=0 hpet=disable clocksource=tsc tsc=reliable intel_pstate=disable intel_idle.max_cstate=0 intel.max_cstate=0 processor.max_cstate=0 processor_idle.max_cstate=0 \
                    rcupdate.rcu_cpu_stall_suppress=1 mce=off nmi_watchdog=0 nosoftlockup noht numa_balancing=disable hugepages=1024 rcu_nocb_poll=1024 irqaffinity=0 isolcpus=1,3 rcu_nocbs=1,3 nohz_full=1,3 \
                    i915.enable_rc6=0 i915.enable_dc=0 i915.disable_power_well=0 "
OSTREE_KERNEL_ARGS:sota:append:intel-corei7-64:xenomai3 = " ${XENOMAI_KERNEL_ARGS} "
OSTREE_KERNEL_ARGS:sota:append:intel-corei7-64:xenomai4 = " ${XENOMAI_KERNEL_ARGS} "

# GRUB keeps building images for the devices in the field; set it to "systemd-boot" in
# local.conf for new devices. meta-updater derives EFI_PROVIDER and WKS_FILE from it.
OSTREE_BOOTLOADER ?= "grub"
# systemd-boot devices keep /boot on an XBOOTLDR partition next to the ESP, both 512 MiB. The
# size can't change once devices ship, so it doesn't follow meta-updater's default.
OSTREE_SEPARATE_BOOT ?= "${@'1' if d.getVar('OSTREE_BOOTLOADER') == 'systemd-boot' else '0'}"
OSTREE_EFI_SIZE ?= "524288"
OSTREE_DEPLOY_DEVICETREE:intel-corei7-64 = "0"
SOTA_CLIENT_FEATURES:remove = "ubootenv"
UBOOT_BINARY_OTA_IGNORE:intel-corei7-64 = "1"

IMAGE_FSTYPES_REMOVE = "hddimg teziimg"
IMAGE_FSTYPES:append = " wic.vmdk wic.vdi"

hostname:pn-base-files = "torizon-x86"

PREFERRED_PROVIDER_u-boot-default-script = ""
PREFERRED_PROVIDER_virtual/dtb = ""

PREFERRED_PROVIDER_virtual/kernel:intel-corei7-64 = "linux-yocto"
PREFERRED_VERSION_linux-yocto:intel-corei7-64 ?= "6.6%"

PREFERRED_PROVIDER_virtual/kernel:xenomai3 = "linux-xenomai-3"
PREFERRED_VERSION_linux-xenomai-3 ?= "5.10.%"

PREFERRED_PROVIDER_virtual/kernel:xenomai4 = "linux-xenomai-4"
PREFERRED_VERSION_linux-xenomai-4 = "5.10.%"

# greenboot's boot counting through the GRUB environment; systemd-boot counts boots itself.
IMAGE_INSTALL:append = "${@oe.utils.conditional('OSTREE_BOOTLOADER', 'grub', ' grub-ota-fallback', '', d)}"
# The ESP and XBOOTLDR of the boot disk, automounted; mounting by label could pick another disk.
IMAGE_INSTALL:append = "${@oe.utils.conditional('OSTREE_BOOTLOADER', 'systemd-boot', ' ostree-boot-mounts', '', d)}"
IMAGE_INSTALL:remove = " minnowboard-efi-startup network-configuration"
# Default linux-yocto inherits toradex-kernel-localversion (KERNEL_LOCALVERSION
# = -${TDX_VERSION}); these extensions apply only to the xenomai kernels.
LINUX_VERSION_EXTENSION:xenomai3 ?= "-torizon-${LINUX_KERNEL_TYPE}-xenomai3"
LINUX_VERSION_EXTENSION:xenomai4 ?= "-torizon-${LINUX_KERNEL_TYPE}-xenomai4"
