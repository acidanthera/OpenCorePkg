/** @file
  Apple progress bar protocol.

  Copyright (c) 2026, ilikesn0w. All rights reserved.
  SPDX-License-Identifier: BSD-3-Clause
**/

#ifndef APPLE_PROGRESS_BAR_H
#define APPLE_PROGRESS_BAR_H

/**
  Apple progress bar protocol GUID.
  E5EA4991-4E67-4E1F-9F86-B59F8DA32AEF
**/
#define APPLE_PROGRESS_BAR_PROTOCOL_GUID \
  { 0xE5EA4991, 0x4E67, 0x4E1F,     \
     { 0x9F, 0x86, 0xB5, 0x9F, 0x8D, 0xA3, 0x2A, 0xEF }}

#define APPLE_PROGRESS_BAR_PROTOCOL_VERSION  2

typedef
VOID
(EFIAPI *APPLE_PROGRESS_BAR_UPDATE_PROGRESS)(
  IN UINT64 CurrentProgress
  );

typedef
VOID
(EFIAPI *APPLE_PROGRESS_BAR_SET_TOTAL_PROGRESS)(
  IN UINT64 TotalProgress
  );

typedef
VOID
(EFIAPI *APPLE_PROGRESS_BAR_SET_BASE_PROGRESS)(
  IN UINT64 BaseProgress
  );

typedef struct {
  UINTN                                    Version;
  APPLE_PROGRESS_BAR_UPDATE_PROGRESS       UpdateProgress;   ///< Present as of version 1.
  APPLE_PROGRESS_BAR_SET_TOTAL_PROGRESS    SetTotalProgress; ///< Present as of version 1.
  APPLE_PROGRESS_BAR_SET_BASE_PROGRESS     SetBaseProgress;  ///< Present as of version 2.
} APPLE_PROGRESS_BAR_PROTOCOL;

extern EFI_GUID  gAppleProgressBarProtocolGuid;

#endif // APPLE_PROGRESS_BAR_H
