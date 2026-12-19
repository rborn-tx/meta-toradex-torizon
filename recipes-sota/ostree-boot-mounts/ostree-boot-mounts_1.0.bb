SUMMARY = "Automount the ESP and XBOOTLDR of the disk that holds the OSTree root"
DESCRIPTION = "A systemd generator that mounts XBOOTLDR at /boot and the ESP at /efi, \
or the ESP at /boot without XBOOTLDR, picking them by GPT type on the disk of /sysroot \
rather than by label, so that no other disk can take their place."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://ostree-boot-mounts-generator"

S = "${WORKDIR}"

inherit allarch

RDEPENDS:${PN} = "util-linux-blkid"

do_install() {
    install -d ${D}${systemd_unitdir}/system-generators
    install -m 0755 ${S}/ostree-boot-mounts-generator ${D}${systemd_unitdir}/system-generators/
}

FILES:${PN} = "${systemd_unitdir}/system-generators"
