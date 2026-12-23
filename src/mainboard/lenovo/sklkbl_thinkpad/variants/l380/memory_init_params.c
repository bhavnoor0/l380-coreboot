/* SPDX-License-Identifier: GPL-2.0-only */

/*
 * Modeled on variants/t480/memory_init_params.c, NOT x280 or x380_yoga.
 * Reason: the L380 has two socketed SO-DIMM slots (confirmed from the
 * official spec sheet: "Memory Slots: 2x SO-DIMM", "Memory Form Factor:
 * SO-DIMM", DDR4-2400), so SPD is read live over SMBus from the DIMMs
 * themselves -- there is no soldered memory and no mainboard_find_spd_data()
 * CBFS blob needed, unlike x280/x380_yoga.
 *
 * ASSUMPTION TO VERIFY: SMBus addresses 0x50/0x51 for DIMM0/DIMM1 are the
 * near-universal default on this chipset generation, matching T480 exactly.
 * This is extremely likely correct (same PCH, same era, same slot config)
 * but has not been confirmed against your actual board. If RAM detection
 * fails at the first boot attempt, this is the first thing to check --
 * trace JDIMM1/JDIMM2 SMBus address-select straps on the schematic.
 */

#include <soc/romstage.h>
#include <spd_bin.h>

void mainboard_memory_init_params(FSPM_UPD *mupd)
{
	FSP_M_CONFIG *mem_cfg = &mupd->FspmConfig;
	mem_cfg->DqPinsInterleaved = true;		/* DDR_DQ in interleave mode */
	mem_cfg->CaVrefConfig      = 2;		/* VREF_CA to CH_A and VREF_DQ_B to CH_B */
	mem_cfg->MemorySpdDataLen  = CONFIG_DIMM_SPD_SIZE;

	/* Get SPD for memory slots */
	struct spd_block blk = { .addr_map = { 0x50, 0x51, } };
	get_spd_smbus(&blk);
	dump_spd_info(&blk);

	mem_cfg->MemorySpdPtr00    = (uintptr_t)blk.spd_array[0];
	mem_cfg->MemorySpdPtr10    = (uintptr_t)blk.spd_array[1];
}
