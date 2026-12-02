//Boot state file and handover record for trial starts, rollback and helper
//images.
#ifndef __BOOTSTATE_H__
#define __BOOTSTATE_H__

#include <stdbool.h>
#include <stdint.h>

#define BOOTSTATE_SLOT_NONE 0xFF

enum BOOTSTATE_KIND {
  BOOTSTATE_KIND_NONE = 0,
  BOOTSTATE_KIND_TRIAL = 1,
  BOOTSTATE_KIND_HELPER = 2,
};

enum BOOTSTATE_RESULT {
  BOOTSTATE_RESULT_NONE = 0,
  BOOTSTATE_RESULT_CONFIRMED = 1,
  BOOTSTATE_RESULT_ROLLED_BACK = 2,
  BOOTSTATE_RESULT_HELPER_DONE = 3,
  BOOTSTATE_RESULT_HELPER_FAILED = 4,
};

typedef struct sBootState {
  uint8_t activeSlot;
  uint8_t nextSlot;
  uint8_t nextKind;
  uint8_t tries;
  uint8_t helperTask;
  uint8_t lastResult;
  uint8_t helperSlot;
  uint32_t rolledBackBuild;
} sBootState;

//Reads the state file named by "stateFile"; false when it is missing or
//invalid.
bool BootState_Read(const char* path, sBootState* state);
bool BootState_Write(const char* path, const sBootState* state);

//Build number (offset 8 of the build block) of a slot file; 0 if unreadable.
uint32_t BootState_ImageBuild(const char* imagePath);

//Writes the handover record at 0x20003FE0. Must be the last
//memory write before the jump.
void BootState_WriteHandover(uint8_t slot, uint8_t kind, uint32_t bootloaderWord);

#endif
