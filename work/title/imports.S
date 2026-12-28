#include "macros.inc"
xbox360_stub KeDelayExecutionThread, 0x0100005a
xbox360_stub KeQuerySystemTime, 0x01000084
xbox360_stub NetDll_WSAStartup, 0x01010001
xbox360_stub NetDll_XNetDnsLookup, 0x01010043
xbox360_stub NetDll_XNetDnsRelease, 0x01010044
xbox360_stub NetDll_XNetStartup, 0x01010033
xbox360_stub NetDll_closesocket, 0x01010004
xbox360_stub NetDll_connect, 0x0101000c
xbox360_stub NetDll_recv, 0x01010012
xbox360_stub NetDll_send, 0x01010016
xbox360_stub NetDll_setsockopt, 0x01010007
xbox360_stub NetDll_socket, 0x01010003
xbox360_stub XamGetOverlappedResult, 0x010101fb
xbox360_noreturn XamLoaderTerminateTitle, 0x010101a9
xbox360_stub XeCryptRandom, 0x0100018a
.ifndef XamShowMessageBoxUI
	xbox360_function XamShowMessageBoxUI
	xbox360_frame 0x60
	li 12, 0
	stw 12, 0x50(1)
	lwz 11, 0x68(1)
	stw 11, 0x54(1)
	xbox360_call XamShowMessageBoxUI
	xbox360_return 0x60
	xbox360_end XamShowMessageBoxUI, 0x010102ca
.endif
xbox360_stub ExAllocatePool, 0x01000009
xbox360_stub ExFreePool, 0x0100000f
xbox360_stub XAudioRegisterRenderDriverClient, 0x010001f3
xbox360_stub XAudioUnregisterRenderDriverClient, 0x010001f4
xbox360_stub XAudioSubmitRenderDriverFrame, 0x010001f5
xbox360_stub NtClose, 0x010000cf
xbox360_stub NtCreateEvent, 0x010000d1
