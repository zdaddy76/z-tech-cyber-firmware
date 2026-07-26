# Z Tech Cyber firmware profile.
# Keep the complete official tool set and add only the branded startup service.
FIRMWARE_ORIGIN = "Z Tech Cyber"
DIST_SUFFIX = "ztech-cyber"
UPDATE_SPLASH = "update_ztech"

if "ztech_startup" not in FIRMWARE_APPS["default"]:
    FIRMWARE_APPS["default"].append("ztech_startup")
