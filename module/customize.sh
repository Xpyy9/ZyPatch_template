#!/system/bin/sh

# NERZyPatch Module Installation Script
# Runs during module installation via APatch

SKIPUNZIP=1

ui_print "========================================"
ui_print "  NERZyPatch - Zygisk Module for APatch"
ui_print "========================================"

# Check if running on APatch
if [ ! -d "/data/adb/ap" ]; then
    ui_print "! This module requires APatch"
    abort "! APatch not detected"
fi

# Check Android API level (Android 8.1+)
if [ "$API" -lt 27 ]; then
    ui_print "! This module requires Android 8.1 (API 27) or higher"
    abort "! Current API level: $API"
fi

ui_print "- Device architecture: $ARCH"

# Extract module files
ui_print "- Extracting module files..."
unzip -o "$ZIPFILE" -x 'META-INF/*' -d "$MODPATH" >&2

# Set permissions
ui_print "- Setting permissions..."
set_perm_recursive "$MODPATH" 0 0 0755 0644
set_perm "$MODPATH/zygisk/nerzypatch.so" 0 0 0755

ui_print "- Installation complete!"
ui_print "- Please reboot to activate the module."
