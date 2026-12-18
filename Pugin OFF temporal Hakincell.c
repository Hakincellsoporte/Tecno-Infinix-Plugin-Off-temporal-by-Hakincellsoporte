/*
 * Hakincellsoporte  —  MTK FRP + PLUGIN  Command Reference
 * op_key : "mtk_plugin_frp"
 *
 * (c) Hakincellsoporte
 */

#include <stdio.h>
#include <string.h>

/* ----------------------------------------------------------------
 *  STAGE 1  —  META Mode
 * ---------------------------------------------------------------- */

static const char *META_HANDSHAKE[] = {
    "READY",
    "METAMETA",
    "SLASTART",
    "Switched to META Mode : OK",
    NULL
};

static const char *CMD_MISC_WIPE[] = {
    "(echo boot-recovery; echo --wipe_data) | dd of=/dev/block/by-name/misc bs=1 conv=notrunc",
    NULL
};

static const char *CMD_ENABLE_ADB[] = {
    "setprop persist.sys.usb.config mtp,adb",
    "setprop sys.usb.config mtp,adb; setprop persist.sys.usb.config mtp,adb",
    NULL
};

static const char *CMD_PROINFO_BACKUP[] = {
    "dd if=\"$p\" of=/sdcard/wlg_backup/proinfo_2a0000.bak bs=1 skip=2752512 count=1648",
    "dd if=\"$p\" of=/data/local/tmp/wlg_backup/proinfo_2a0000.bak bs=1 skip=2752512 count=1648",
    "dd if=/dev/zero of=\"$p\" bs=1 seek=2752512 count=1648 conv=notrunc",
    "echo __PROINFO_REPAIRED__",
    NULL
};

static const char *CMD_CLEAR_MISC[] = {
    "dd of=/dev/block/by-name/misc             bs=1 seek=0  conv=notrunc",
    "dd of=/dev/block/by-name/misc             bs=1 seek=64 conv=notrunc",
    "dd of=/dev/block/bootdevice/by-name/misc  bs=1 seek=0  conv=notrunc",
    NULL
};

static const char *CMD_REBOOT[] = {
    "sleep 1; sync",
    "setprop sys.powerctl reboot",
    NULL
};

/* ----------------------------------------------------------------
 *  STAGE 2  —  Android booted  +  ADB
 * ---------------------------------------------------------------- */

static const char *CMD_CLEANUP[] = {
    "rm -rf /data/local/tmp/.aegis_ko /data/local/tmp/.aegis_assets"
    "       /data/local/tmp/.dfa1 /data/local/tmp/.dfa1i",
    "am force-stop $p",
    NULL
};

static const char *CMD_REBUILD_PERSIST[] = {
    "mke2fs -F -t ext4 -b 4096 \"$P\"",
    "mount -t ext4 \"$P\" /mnt/vendor/persist",
    "mount -t ext4 \"$P\" /persist",
    "mkdir -p \"$M/telephony\" \"$M/data\" \"$M/ims\" \"$M/fingerprint\" \"$M/sensors\"",
    "chmod -R 0775 \"$M\"",
    "chmod 0770 \"$M/fingerprint\"",
    NULL
};

static const char *CMD_DIALER_REPAIR[] = {
    "dd if=/dev/zero of=\"$PI\" bs=1 seek=2752512 count=1648 conv=notrunc",
    "dd if=/dev/zero of=\"$MD\" bs=1 seek=790528  count=1648 conv=notrunc",
    NULL
};

static const char *CMD_VOLTE[] = {
    "pm clear com.android.providers.telephony",
    "pm clear com.android.phone",
    "setprop persist.vendor.radio.ims_support    1",
    "setprop persist.vendor.radio.volte_support  1",
    "setprop persist.sys.ims.support             1",
    "setprop persist.dbg.volte_avail_ovr         1",
    "setprop persist.dbg.vt_avail_ovr            1",
    "setprop persist.dbg.wfc_avail_ovr           1",
    NULL
};

static const char *CMD_PLUGIN_OFF[] = {
    "setprop persist.sys.anticrack.support    0",
    "setprop persist.vendor.anticrack.support 0",
    "sync; exit 0",
    NULL
};
