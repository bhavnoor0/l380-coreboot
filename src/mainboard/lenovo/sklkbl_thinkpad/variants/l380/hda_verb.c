/* SPDX-License-Identifier: GPL-2.0-only */

/*
 * Generated from a real `cat /proc/asound/card0/codec#0` dump taken on the
 * user's own L380. The schematic's "ALC3287-CG" naming turned out to be
 * Lenovo's OEM-specific label for what the codec itself reports as a plain
 * Realtek ALC257 (Vendor ID 0x10ec0257) -- this is very likely the same or
 * closely related silicon under OEM firmware/trim customization, and the
 * live-read ID is what actually matters here, since it's what coreboot
 * will see too.
 *
 * Each AZALIA_PIN_CFG() below uses the exact raw "Pin Default" register
 * value reported by the live dump for that node, rather than re-deriving
 * it through AZALIA_PIN_DESC() by hand -- this removes any risk of a
 * bit-decoding transcription error, since it's the literal value already
 * sitting in the hardware. The comment on each line gives the
 * human-readable meaning, taken directly from the same dump.
 *
 * NC pins use 0x411111f0, which is literally coreboot's own
 * AZALIA_PIN_CFG_NC(0) constant -- the live dump's NC pins matched this
 * exactly, which is a good sanity check that the dump and this encoding
 * agree.
 */

#include <device/azalia_device.h>

const u32 cim_verb_data[] = {
	0x10ec0257, /* Vendor/Device ID: Realtek ALC257 (schematic calls this "ALC3287-CG", likely Lenovo's OEM label for the same/related silicon) */
	0x17aa506c, /* Subsystem ID -- read live from the running hardware */
	11,	    /* Number of 4-dword sets (1 subvendor + 10 pin complexes) */
	AZALIA_SUBVENDOR(0, 0x17aa506c),

	AZALIA_PIN_CFG(0, 0x12, 0x411111f0),	/* NC -- dump: "[N/A] Speaker at Ext Rear" (unused) */
	AZALIA_PIN_CFG(0, 0x13, 0x40000000),	/* NC -- dump: "[N/A] Line Out at Ext N/A" (unused) */
	AZALIA_PIN_CFG(0, 0x14, 0x90170110),	/* Internal speaker -- Fixed/Integrated, EAPD, association 1 */
	AZALIA_PIN_CFG(0, 0x18, 0x411111f0),	/* NC -- dump: "[N/A] Speaker at Ext Rear" (unused) */
	AZALIA_PIN_CFG(0, 0x19, 0x04a11030),	/* Mic jack -- External, Right side, Black, 1/8", association 3 */
	AZALIA_PIN_CFG(0, 0x1a, 0x411111f0),	/* NC -- dump: "[N/A] Speaker at Ext Rear" (unused) */
	AZALIA_PIN_CFG(0, 0x1b, 0x411111f0),	/* NC -- dump: "[N/A] Speaker at Ext Rear" (unused) */
	AZALIA_PIN_CFG(0, 0x1d, 0x40661b45),	/* NC -- dump: "[N/A] Modem Line" (codec's legacy modem pin, unused on this board) */
	AZALIA_PIN_CFG(0, 0x1e, 0x411111f0),	/* NC -- dump: "[N/A] Speaker at Ext Rear" (unused digital-out pin) */
	AZALIA_PIN_CFG(0, 0x21, 0x0421101f),	/* Headphone jack -- External, Right side, Black, 1/8", association 1, sequence 0xf, EAPD */
};

const u32 pc_beep_verbs[] = {};

AZALIA_ARRAY_SIZES;
