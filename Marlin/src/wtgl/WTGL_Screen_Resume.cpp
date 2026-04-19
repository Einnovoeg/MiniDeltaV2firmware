/**
* Copyright (C) 2021 WEEDO3D Perron
*/

#include "../MarlinCore.h"
#include "../sd/cardreader.h"
#include "../feature/powerloss.h"
#include "../gcode/queue.h"
#include "../module/planner.h"
#include "WTGL_Screen_Resume.h"
#include "WTGL_Manager.h"

void WTGL_Screen_Resume::Init()
{
	holdontime = getcurrenttime();
	state = DSEP_ERROR;

	if (!card.isMounted() && (uint8_t)IS_SD_INSERTED())
		card.mount();

	if (!card.isMounted())
	{
		wtgl.ShowLog("Error: TF card not found");
		return;
	}

	const bool has_recovery_file = recovery.exists();
	recovery.load();

	if (!has_recovery_file)
	{
		wtgl.ShowLog("Error: No saved print job");
		return;
	}

	if (!recovery.valid())
	{
		// Clear bad recovery data so the printer doesn't loop back into a
		// corrupted resume flow on the next boot.
		recovery.purge();
		wtgl.ShowLog("Error: Invalid saved job cleared");
		return;
	}

	ShowRecoveryInfo();
	wtgl.ShowLog("Resuming saved print...");
	state = DSEP_START;
}

void WTGL_Screen_Resume::Update()
{
	switch (state)
	{
	case DSEP_START:
		// Reuse Marlin's built-in M1000 handler so the touchscreen resume path
		// stays aligned with the canonical power-loss recovery implementation.
		if (!planner.has_blocks_queued() && queue.length == 0)
		{
			queue.enqueue_now_P(PSTR("M1000"));
			state = DSEP_COMPLETE;
		}
		break;

	case DSEP_COMPLETE:
	case DSEP_ERROR:
		break;

	default:
		break;
	}
}

void WTGL_Screen_Resume::KeyProcess(uint16_t addr, uint8_t *data, uint8_t data_length)
{
	UNUSED(addr);
	UNUSED(data);
	UNUSED(data_length);
}


void WTGL_Screen_Resume::ShowRecoveryInfo()
{
    SERIAL_ECHOLNPAIR(" Job Recovery Info...\nvalid_head:", int(recovery.info.valid_head), " valid_foot:", int(recovery.info.valid_foot));
    if (recovery.info.valid_head) {
      if (recovery.info.valid_head == recovery.info.valid_foot) {
        SERIAL_ECHOPGM("current_position: ");
        LOOP_XYZE(i) {
          if (i) SERIAL_CHAR(',');
          SERIAL_ECHO(recovery.info.current_position[i]);
        }
        SERIAL_EOL();

		SERIAL_ECHOLNPAIR("zoffset: ", recovery.info.zoffset);

        #if HAS_HOME_OFFSET
          SERIAL_ECHOPGM("home_offset: ");
          LOOP_XYZ(i) {
            if (i) SERIAL_CHAR(',');
            SERIAL_ECHO(recovery.info.home_offset[i]);
          }
          SERIAL_EOL();
        #endif

        #if HAS_POSITION_SHIFT
          SERIAL_ECHOPGM("position_shift: ");
          LOOP_XYZ(i) {
            if (i) SERIAL_CHAR(',');
            SERIAL_ECHO(recovery.info.position_shift[i]);
          }
          SERIAL_EOL();
        #endif

        SERIAL_ECHOLNPAIR("feedrate: ", recovery.info.feedrate);

        #if EXTRUDERS > 1
          SERIAL_ECHOLNPAIR("active_extruder: ", int(recovery.info.active_extruder));
        #endif

        #if HOTENDS
          SERIAL_ECHOPGM("target_temperature: ");
          HOTEND_LOOP() {
            SERIAL_ECHO(recovery.info.target_temperature[e]);
            if (e < HOTENDS - 1) SERIAL_CHAR(',');
          }
          SERIAL_EOL();
        #endif

        #if HAS_HEATED_BED
          SERIAL_ECHOLNPAIR("target_temperature_bed: ", recovery.info.target_temperature_bed);
        #endif

        #if FAN_COUNT
          SERIAL_ECHOPGM("fan_speed: ");
          FANS_LOOP(i) {
            SERIAL_ECHO(int(recovery.info.fan_speed[i]));
            if (i < FAN_COUNT - 1) SERIAL_CHAR(',');
          }
          SERIAL_EOL();
        #endif

        #if HAS_LEVELING
          SERIAL_ECHOLNPAIR("leveling: ", int(recovery.info.leveling), "\n fade: ", int(recovery.info.fade));
        #endif

        SERIAL_ECHOLNPAIR("sd_filename: ", recovery.info.sd_filename);
        SERIAL_ECHOLNPAIR("sdpos: ", recovery.info.sdpos);
        SERIAL_ECHOLNPAIR("print_job_elapsed: ", recovery.info.print_job_elapsed);
      }
      else
        SERIAL_ECHOLNPGM("INVALID DATA");
    }
    SERIAL_ECHOLNPGM("---");
}
