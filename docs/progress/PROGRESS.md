# Grand Theft Auto IV: rewrite progress

Generated on 2026-12-26 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1502 (e3448e23). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 225 | 237 | 95% | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 34,371 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 118 | 1,990 | 5.9% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 130 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 3,999 | 2,316,491 | 0.2% | PowerPC instructions of the original |

## System calls

The 237 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **opt-in**: bound to any360::sys behind a flag that is off by default: ReXGlue's runtime answers it. **ready**: native in Any360, its binding not in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | opt-in | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|---|
| stateless | 34 | 0 | 0 | 0 | 0 | 0 | 0 | 34 |
| files | 25 | 0 | 0 | 0 | 0 | 0 | 0 | 25 |
| objects | 24 | 0 | 0 | 0 | 0 | 0 | 0 | 24 |
| threads | 30 | 0 | 0 | 0 | 0 | 0 | 0 | 30 |
| memory | 16 | 0 | 0 | 0 | 0 | 0 | 0 | 16 |
| xam | 72 | 0 | 0 | 0 | 0 | 1 | 0 | 73 |
| input | 6 | 0 | 0 | 0 | 0 | 0 | 0 | 6 |
| audio | 8 | 0 | 0 | 0 | 0 | 0 | 0 | 8 |
| video | 10 | 0 | 0 | 11 | 0 | 0 | 0 | 21 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgPrint` | any360 |
| stateless | xboxkrnl | `ExGetXConfigSetting` | any360 |
| stateless | xboxkrnl | `KeBugCheck` | any360 |
| stateless | xboxkrnl | `KeBugCheckEx` | any360 |
| stateless | xboxkrnl | `RtlCaptureContext` | any360 |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlCompareStringN` | any360 |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | any360 |
| stateless | xboxkrnl | `RtlInitAnsiString` | any360 |
| stateless | xboxkrnl | `RtlInitUnicodeString` | any360 |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | any360 |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | any360 |
| stateless | xboxkrnl | `RtlRaiseException` | any360 |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | any360 |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | any360 |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | any360 |
| stateless | xboxkrnl | `RtlUnwind` | any360 |
| stateless | xboxkrnl | `RtlUpcaseUnicodeChar` | any360 |
| stateless | xam | `XGetAVPack` | any360 |
| stateless | xam | `XGetGameRegion` | any360 |
| stateless | xam | `XGetLanguage` | any360 |
| stateless | xam | `XamGetExecutionId` | any360 |
| stateless | xam | `XamGetSystemVersion` | any360 |
| stateless | xam | `XamVoiceClose` | any360 |
| stateless | xam | `XamVoiceCreate` | any360 |
| stateless | xam | `XamVoiceHeadsetPresent` | any360 |
| stateless | xam | `XamVoiceSubmitPacket` | any360 |
| stateless | xboxkrnl | `XeCryptSha` | any360 |
| stateless | xboxkrnl | `XeKeysConsolePrivateKeySign` | any360 |
| stateless | xboxkrnl | `XeKeysConsoleSignatureVerification` | any360 |
| stateless | xboxkrnl | `__C_specific_handler` | any360 |
| stateless | xboxkrnl | `_vsnprintf` | any360 |
| stateless | xboxkrnl | `sprintf` | any360 |
| files | xboxkrnl | `IoCheckShareAccess` | any360 |
| files | xboxkrnl | `IoCompleteRequest` | any360 |
| files | xboxkrnl | `IoCreateDevice` | any360 |
| files | xboxkrnl | `IoDeleteDevice` | any360 |
| files | xboxkrnl | `IoDismountVolume` | any360 |
| files | xboxkrnl | `IoDismountVolumeByFileHandle` | any360 |
| files | xboxkrnl | `IoInvalidDeviceRequest` | any360 |
| files | xboxkrnl | `IoRemoveShareAccess` | any360 |
| files | xboxkrnl | `IoSetShareAccess` | any360 |
| files | xboxkrnl | `NtCreateFile` | any360 |
| files | xboxkrnl | `NtDeviceIoControlFile` | any360 |
| files | xboxkrnl | `NtFlushBuffersFile` | any360 |
| files | xboxkrnl | `NtOpenFile` | any360 |
| files | xboxkrnl | `NtQueryDirectoryFile` | any360 |
| files | xboxkrnl | `NtQueryFullAttributesFile` | any360 |
| files | xboxkrnl | `NtQueryInformationFile` | any360 |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | any360 |
| files | xboxkrnl | `NtReadFile` | any360 |
| files | xboxkrnl | `NtReadFileScatter` | any360 |
| files | xboxkrnl | `NtSetInformationFile` | any360 |
| files | xboxkrnl | `NtWriteFile` | any360 |
| files | xboxkrnl | `ObCreateSymbolicLink` | any360 |
| files | xboxkrnl | `ObDeleteSymbolicLink` | any360 |
| files | xboxkrnl | `StfsControlDevice` | any360 |
| files | xboxkrnl | `StfsCreateDevice` | any360 |
| objects | xboxkrnl | `KeInitializeSemaphore` | any360 |
| objects | xboxkrnl | `KeReleaseSemaphore` | any360 |
| objects | xboxkrnl | `KeResetEvent` | any360 |
| objects | xboxkrnl | `KeSetEvent` | any360 |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | any360 |
| objects | xboxkrnl | `KeWaitForSingleObject` | any360 |
| objects | xboxkrnl | `NtCancelTimer` | any360 |
| objects | xboxkrnl | `NtClearEvent` | any360 |
| objects | xboxkrnl | `NtClose` | any360 |
| objects | xboxkrnl | `NtCreateEvent` | any360 |
| objects | xboxkrnl | `NtCreateMutant` | any360 |
| objects | xboxkrnl | `NtCreateSemaphore` | any360 |
| objects | xboxkrnl | `NtCreateTimer` | any360 |
| objects | xboxkrnl | `NtDuplicateObject` | any360 |
| objects | xboxkrnl | `NtReleaseMutant` | any360 |
| objects | xboxkrnl | `NtReleaseSemaphore` | any360 |
| objects | xboxkrnl | `NtSetEvent` | any360 |
| objects | xboxkrnl | `NtSetTimerEx` | any360 |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | any360 |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `ObDereferenceObject` | any360 |
| objects | xboxkrnl | `ObIsTitleObject` | any360 |
| objects | xboxkrnl | `ObReferenceObject` | any360 |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | any360 |
| threads | xboxkrnl | `ExCreateThread` | any360 |
| threads | xboxkrnl | `ExTerminateThread` | any360 |
| threads | xboxkrnl | `HalReturnToFirmware` | any360 |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KeDelayExecutionThread` | any360 |
| threads | xboxkrnl | `KeEnterCriticalRegion` | any360 |
| threads | xboxkrnl | `KeGetCurrentProcessType` | any360 |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | any360 |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | any360 |
| threads | xboxkrnl | `KeQuerySystemTime` | any360 |
| threads | xboxkrnl | `KeRaiseIrqlToDpcLevel` | any360 |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | any360 |
| threads | xboxkrnl | `KeResumeThread` | any360 |
| threads | xboxkrnl | `KeSetAffinityThread` | any360 |
| threads | xboxkrnl | `KeSetBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeSetDisableBoostThread` | any360 |
| threads | xboxkrnl | `KeTlsAlloc` | any360 |
| threads | xboxkrnl | `KeTlsFree` | any360 |
| threads | xboxkrnl | `KeTlsGetValue` | any360 |
| threads | xboxkrnl | `KeTlsSetValue` | any360 |
| threads | xboxkrnl | `KeTryToAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KfAcquireSpinLock` | any360 |
| threads | xboxkrnl | `KfLowerIrql` | any360 |
| threads | xboxkrnl | `KfReleaseSpinLock` | any360 |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | any360 |
| threads | xboxkrnl | `NtResumeThread` | any360 |
| threads | xboxkrnl | `RtlEnterCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | any360 |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | any360 |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | any360 |
| memory | xboxkrnl | `ExAllocatePoolTypeWithTag` | any360 |
| memory | xboxkrnl | `ExFreePool` | any360 |
| memory | xboxkrnl | `KeLockL2` | any360 |
| memory | xboxkrnl | `KeUnlockL2` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | any360 |
| memory | xboxkrnl | `MmFreePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmGetPhysicalAddress` | any360 |
| memory | xboxkrnl | `MmQueryAddressProtect` | any360 |
| memory | xboxkrnl | `MmQueryAllocationSize` | any360 |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | any360 |
| memory | xboxkrnl | `NtFreeVirtualMemory` | any360 |
| memory | xboxkrnl | `NtQueryVirtualMemory` | any360 |
| memory | xboxkrnl | `RtlFreeAnsiString` | any360 |
| memory | xboxkrnl | `RtlUnicodeStringToAnsiString` | any360 |
| memory | xam | `XamAlloc` | any360 |
| memory | xam | `XamFree` | any360 |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | any360 |
| xam | xam | `NetDll_WSACleanup` | any360 |
| xam | xam | `NetDll_WSAGetLastError` | any360 |
| xam | xam | `NetDll_WSAStartup` | any360 |
| xam | xam | `NetDll_XNetCleanup` | any360 |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | any360 |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | any360 |
| xam | xam | `NetDll_XNetQosListen` | any360 |
| xam | xam | `NetDll_XNetQosLookup` | any360 |
| xam | xam | `NetDll_XNetQosRelease` | any360 |
| xam | xam | `NetDll_XNetServerToInAddr` | any360 |
| xam | xam | `NetDll_XNetStartup` | any360 |
| xam | xam | `NetDll_XNetUnregisterInAddr` | any360 |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | any360 |
| xam | xam | `NetDll_accept` | any360 |
| xam | xam | `NetDll_bind` | any360 |
| xam | xam | `NetDll_closesocket` | any360 |
| xam | xam | `NetDll_connect` | any360 |
| xam | xam | `NetDll_getsockname` | any360 |
| xam | xam | `NetDll_inet_addr` | any360 |
| xam | xam | `NetDll_ioctlsocket` | any360 |
| xam | xam | `NetDll_listen` | any360 |
| xam | xam | `NetDll_recv` | any360 |
| xam | xam | `NetDll_recvfrom` | any360 |
| xam | xam | `NetDll_select` | any360 |
| xam | xam | `NetDll_send` | any360 |
| xam | xam | `NetDll_sendto` | any360 |
| xam | xam | `NetDll_setsockopt` | any360 |
| xam | xam | `NetDll_shutdown` | any360 |
| xam | xam | `NetDll_socket` | any360 |
| xam | xam | `XMsgCancelIORequest` | any360 |
| xam | xam | `XMsgInProcessCall` | any360 |
| xam | xam | `XMsgStartIORequest` | any360 |
| xam | xam | `XMsgStartIORequestEx` | any360 |
| xam | xam | `XNotifyGetNext` | any360 |
| xam | xam | `XNotifyPositionUI` | any360 |
| xam | xam | `XamContentClose` | any360 |
| xam | xam | `XamContentCreateEnumerator` | any360 |
| xam | xam | `XamContentCreateEx` | any360 |
| xam | xam | `XamContentGetCreator` | any360 |
| xam | xam | `XamContentGetDeviceData` | any360 |
| xam | xam | `XamContentSetThumbnail` | any360 |
| xam | xam | `XamCreateEnumeratorHandle` | any360 |
| xam | xam | `XamEnumerate` | any360 |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | any360 |
| xam | xam | `XamLoaderLaunchTitle` | any360 |
| xam | xam | `XamLoaderTerminateTitle` | any360 |
| xam | xam | `XamNotifyCreateListener` | any360 |
| xam | xam | `XamSessionCreateHandle` | any360 |
| xam | xam | `XamSessionRefObjByHandle` | any360 |
| xam | xam | `XamShowDeviceSelectorUI` | any360 |
| xam | xam | `XamShowDirtyDiscErrorUI` | any360 |
| xam | xam | `XamShowGamerCardUIForXUID` | any360 |
| xam | xam | `XamShowMessageBoxUIEx` | any360 |
| xam | xam | `XamShowPlayerReviewUI` | any360 |
| xam | xam | `XamShowSigninUI` | any360 |
| xam | xam | `XamTaskCloseHandle` | any360 |
| xam | xam | `XamTaskSchedule` | any360 |
| xam | xam | `XamTaskShouldExit` | any360 |
| xam | xam | `XamUserAreUsersFriends` | any360 |
| xam | xam | `XamUserCheckPrivilege` | any360 |
| xam | xam | `XamUserCreateAchievementEnumerator` | any360 |
| xam | xam | `XamUserCreateStatsEnumerator` | any360 |
| xam | xam | `XamUserGetName` | any360 |
| xam | xam | `XamUserGetSigninInfo` | any360 |
| xam | xam | `XamUserGetSigninState` | any360 |
| xam | xam | `XamUserGetXUID` | any360 |
| xam | xam | `XamUserReadProfileSettings` | any360 |
| xam | xam | `XamUserWriteProfileSettings` | any360 |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | any360 |
| xam | xboxkrnl | `XexGetModuleHandle` | any360 |
| xam | xboxkrnl | `XexGetProcedureAddress` | any360 |
| input | xam | `XamEnableInactivityProcessing` | any360 |
| input | xam | `XamInputGetCapabilities` | any360 |
| input | xam | `XamInputGetKeystrokeEx` | any360 |
| input | xam | `XamInputGetState` | any360 |
| input | xam | `XamInputSetState` | any360 |
| input | xam | `XamResetInactivity` | any360 |
| audio | xboxkrnl | `XAudioGetSpeakerConfig` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolumeChangeMask` | any360 |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | any360 |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XMACreateContext` | any360 |
| audio | xboxkrnl | `XMAReleaseContext` | any360 |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: by default (`--any360_gpu=false` for ReXGlue's GPU).

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| default.xex (the game) | game | 34,371 | 2,169,538 | 0 | 0 | 34,371 | 0% |
| XDK audio (XAudio, XMA) | library | 459 | 36,974 | 2 | 0 | 457 | 0.4% |
| XDK D3D runtime | library | 531 | 28,656 | 97 | 0 | 434 | 18% |
| C runtime (CRT) | library | 299 | 20,645 | 16 | 0 | 283 | 5.4% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 360 | 20,554 | 0 | 0 | 360 | 0% |
| XAPI (Win32 layer over the kernel and XAM) | library | 295 | 16,778 | 3 | 0 | 292 | 1.0% |
| Bink video | middleware | 130 | 16,592 | 0 | 0 | 130 | 0% |
| zlib 1.2.3 | library | 23 | 4,366 | 0 | 0 | 23 | 0% |
| XDK D3DX and XGraphics (shader compiler) | library | 21 | 2,351 | 0 | 0 | 21 | 0% |
| library functions among the game code | library | 2 | 37 | 0 | 0 | 2 | 0% |

<details><summary>The 118 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `8216C968` | XDK audio (XAudio, XMA) | 70 | `ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT` | xdk_natives.cpp |
| `8216D7E0` | XDK audio (XAudio, XMA) | 244 | `ANY360_XDK_BIND_XAUDIO_MIX` | xdk_natives.cpp |
| `8298F098` | C runtime (CRT) | 159 | `CrtSin` | xdk_natives.cpp |
| `8298F168` | C runtime (CRT) | 151 | `CrtCos` | xdk_natives.cpp |
| `8298FD78` | C runtime (CRT) | 113 | `CrtAtan2` | xdk_natives.cpp |
| `8298FEF0` | C runtime (CRT) | 68 | `CrtStrncpy` | xdk_natives.cpp |
| `8298FF50` | C runtime (CRT) | 102 | `CrtFloorNative` | xdk_natives.cpp |
| `82990D60` | C runtime (CRT) | 15 | `CrtCeilNative` | xdk_natives.cpp |
| `829914D0` | C runtime (CRT) | 50 | `CrtAsin` | xdk_natives.cpp |
| `829915A0` | C runtime (CRT) | 22 | `CrtStrrchr` | xdk_natives.cpp |
| `82991E00` | C runtime (CRT) | 19 | `CrtStrncat` | xdk_natives.cpp |
| `82992D08` | C runtime (CRT) | 5 | `CrtToupper` | xdk_natives.cpp |
| `82993598` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_natives.cpp |
| `82993FD8` | C runtime (CRT) | 5 | `CrtTolower` | xdk_natives.cpp |
| `82995D18` | C runtime (CRT) | 10 | `CrtSetExp` | xdk_natives.cpp |
| `82995D40` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `82995D58` | C runtime (CRT) | 13 | `CrtAddExp` | xdk_natives.cpp |
| `82995D90` | C runtime (CRT) | 33 | `CrtSptype` | xdk_natives.cpp |
| `829A0EA8` | XAPI (Win32 layer over the kernel and XAM) | 197 | `XMemCpy` | xdk_natives.cpp |
| `829A9250` | XAPI (Win32 layer over the kernel and XAM) | 6 | `XapiSetLastError` | xdk_natives.cpp |
| `829A92A0` | XAPI (Win32 layer over the kernel and XAM) | 8 | `XapiGetLastError` | xdk_natives.cpp |
| `829C7DB8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C7DE8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C7E18` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C7E50` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `829C7EE0` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `829C7F70` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `829C8000` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `829C8090` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `829C8100` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `829C8170` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `829C81E0` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `829C82E0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C8310` | XDK D3D runtime | 39 | `D3dState` | xdk_natives.cpp |
| `829C83B0` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `829C8508` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `829C8548` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C8578` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C85F0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8628` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C8658` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8690` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C86C8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C86F8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C8728` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8760` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8798` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C87C8` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `829C87E8` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `829C8808` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `829C8828` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `829C8848` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `829C8868` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `829C8888` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `829C88E0` | XDK D3D runtime | 41 | `D3dState` | xdk_natives.cpp |
| `829C89A8` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `829C8A50` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C8CC0` | XDK D3D runtime | 8 | `D3dState` | xdk_natives.cpp |
| `829C8CE0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8D08` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8D30` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8D58` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8D80` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8DA8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `829C8DD0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C9020` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `829C9410` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C9440` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C9468` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C9498` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C9620` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C9650` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C9680` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `829C96B0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `829C9700` | XDK D3D runtime | 48 | `D3dState` | xdk_natives.cpp |
| `829C97F8` | XDK D3D runtime | 34 | `D3dState` | xdk_natives.cpp |
| `829C9890` | XDK D3D runtime | 48 | `D3dState` | xdk_natives.cpp |
| `829C9988` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `829C9A20` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `829C9B10` | XDK D3D runtime | 26 | `D3dState` | xdk_natives.cpp |
| `829C9DD0` | XDK D3D runtime | 19 | `D3dState` | xdk_natives.cpp |
| `829C9E40` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `829C9E90` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `829C9EE0` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `829C9F30` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `829C9F88` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `829C9FE0` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `829CA038` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `829CA0F0` | XDK D3D runtime | 63 | `D3dState` | xdk_natives.cpp |
| `829CA240` | XDK D3D runtime | 71 | `D3dState` | xdk_natives.cpp |
| `829CA360` | XDK D3D runtime | 36 | `D3dState` | xdk_natives.cpp |
| `829CA608` | XDK D3D runtime | 20 | `D3dState` | xdk_natives.cpp |
| `829CA750` | XDK D3D runtime | 153 | `D3dState` | xdk_natives.cpp |
| `829CA9C8` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `829CAA68` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `829D0EE8` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `829D0F48` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `829D0FA8` | XDK D3D runtime | 21 | `D3dState` | xdk_natives.cpp |
| `829D1000` | XDK D3D runtime | 21 | `D3dState` | xdk_natives.cpp |
| `829D1058` | XDK D3D runtime | 111 | `D3dState` | xdk_natives.cpp |
| `829D1310` | XDK D3D runtime | 115 | `D3dState` | xdk_natives.cpp |
| `829D14E0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `829D19A0` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `829D1AC0` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `829D1BE0` | XDK D3D runtime | 72 | `D3dState` | xdk_natives.cpp |
| `829D3728` | XDK D3D runtime | 95 | `D3dState` | xdk_natives.cpp |
| `829D8D00` | XDK D3D runtime | 35 | `D3dState` | xdk_natives.cpp |
| `829D8F78` | XDK D3D runtime | 141 | `ResourceLockOrOriginal` | xdk_natives.cpp |
| `829D92C0` | XDK D3D runtime | 29 | `ResourceAddRefOrOriginal` | xdk_natives.cpp |
| `829D9338` | XDK D3D runtime | 32 | `ResourceReleaseOrOriginal` | xdk_natives.cpp |
| `829D9480` | XDK D3D runtime | 20 | `VertexBufferLockOrOriginal` | xdk_natives.cpp |
| `829D94D0` | XDK D3D runtime | 4 | `D3dState` | xdk_natives.cpp |
| `829D9C38` | XDK D3D runtime | 48 | `D3dDirtyWords` | xdk_natives.cpp |
| `829D9CF8` | XDK D3D runtime | 95 | `FlushWaitGroupOrOriginal` | xdk_natives.cpp |
| `829D9E78` | XDK D3D runtime | 88 | `FlushFetchConstantsOrOriginal` | xdk_natives.cpp |
| `829D9FD8` | XDK D3D runtime | 87 | `D3dDirtyConstants` | xdk_natives.cpp |
| `829DA8D0` | XDK D3D runtime | 84 | `LinkShadersWith` | xdk_natives.cpp |
| `829DE2F0` | XDK D3D runtime | 30 | `D3dState` | xdk_natives.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([the state of each step](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_BINDING.md#state-of-each-step)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
