#ifndef DECLERATIONS
#define DECLERATIONS

#include "types.h"
#include "GUIDs.h"

extern ptr EFISystemTable;
extern ptr EFIImageHandle;

typedef struct efiImageHandle {
	ptr Handle;
} efiImageHandle;


typedef struct efiTableHeader {
	u64 Signature;
	u32 Revision;
	u32 HeaderSize;
	u32 CRC32;
	u32 Reserved;
} efiTableHeader;

typedef struct {
	u16 ScanCode;
	u16 Unicode;
} efiInputKey;

typedef struct {
	i32 MaxMode;
	i32 CurrentMode;
	i32 Attribute;
	i32 CursorColumn;
	i32 CursorRow;
	u8  CursorVisible;
} efiTextOutMode;

typedef struct {
	u16 Year;
	u8	Month;
	u8	Day;
	u8	Hour;
	u8	Minute;
	u8	Second;
	u8	Pad1;
	u32 NanoSeconds;
	i16 TimeZone;
	u8	DayLight;
	u8	Pad2;
} efiTime;

typedef struct {
	u32 Resolution;
	u32 Accuracy;
	u8 SetsToZero;
} efiTimeCaps;

typedef struct {
	u32 Type;
	u32 Pad;
	u64 PhysicalStart;
	u64 VirtualStart;
	u64 NumberOfPages;
	u64 Attribute;
} efiMemoryDescriptor;

typedef struct efiSimpleTextInput {
	u64 (*Reset)				(struct efiSimpleTextInput* This, u8 ExtendedVerification);
	u64 (*ReadKeyStroke)		(struct efiSimpleTextInput* This, efiInputKey*	Key);
	ptr WaitForKey;
} efiSimpleTextInput;

typedef struct efiSimpleTextOutput {
	u64 (*Reset)				(struct efiSimpleTextOutput* This, u8 ExtendedVerification);
	u64 (*OutputString)			(struct efiSimpleTextOutput* This, u16ptr string);
	u64 (*TestString)			(struct efiSimpleTextOutput* This, u16ptr String);
	u64 (*QueryMode)			(struct efiSimpleTextOutput* This, u64 Mode, u64ptr Column, u64ptr Row);
	u64 (*SetMode)				(struct efiSimpleTextOutput* This, u64 Mode);
	u64 (*SetAttribute)			(struct efiSimpleTextOutput* This, u64 Attribute);
	u64 (*ClearScreen)			(struct efiSimpleTextOutput* This);
	u64 (*SetCursorPosition)	(struct efiSimpleTextOutput* This, u64 Column, u64	Row);
	u64 (*EnableCursor)			(struct efiSimpleTextOutput* This, u8 Visible);
	efiTextOutMode* Mode;
} efiSimpleTextOutput;

typedef struct efiRuntimeServices {
	efiTableHeader Header;
	u64 (*GetTime)					(efiTime* Time,	efiTimeCaps* Caps);
	u64 (*SetTime)					(efiTime* Time);
	u64 (*GetWakeupTime)			(u8ptr Enabled,u8ptr Pending, efiTime* Time);
	u64 (*SetWakeupTime)			(u8ptr Enable,	efiTime* Time);
	u64 (*SetVirtualAddressMap)		(u64 MapSize,u64 DescSize, u32 DescVersion, efiMemoryDescriptor* VirtualMap);
	u64 (*ConvertPointer)			(u64 DebugDisposition, addr Address);
	u64 (*GetVariable)				(u16ptr Name, efiGuid* Vendor, u32ptr Attributes, u64ptr DataSize, ptr Data);
	u64 (*GetNextVariableName)		(u64ptr NameSize, u16* Name, efiGuid* Vendor);
	u64 (*SetVariable)				(u16ptr Name, efiGuid* Vendor, u32 Attributes, u64 DataSize, ptr Data);
	u64 (*GetNextHighMonotonicCount)(u32ptr HighCount);
	void(*ResetSystem)				(u32 ResetType, u64 Status, u64 DataSize, ptr ResetData);
	u64 (*UpdateCapsule)			(addr CapsuleArray, u64 Count, u64 ScatterGatherList);
	u64 (*QueryCapsuleCapabilities)	(addr CapsuleArray, u64 Count, u64ptr MaxCapsuleSize, u32ptr ResetType);
	u64 (*QueryVariableInfo)		(u32 Attributes, u64ptr MaxStorage, u64ptr RemainingStorage, u64ptr MaxVarSize);

} efiRuntimeServices;

typedef struct efiBootServices {
	efiTableHeader Header;
	ptr RaiseTPL;
	ptr RestoreTPL;
	u64 (*AllocatePages)(u32 Type, u32 MemoryType, u64 Pages, u64ptr Memory);
	u64 (*FreePages)(u64 Memory, u64 Pages);
	u64 (*GetMemoryMap)(u64ptr MapSize, efiMemoryDescriptor* Map, u64ptr MapKey, u64ptr DescSize, u64ptr DescVersion);
	u64 (*AllocatePool)(u32 MemoryType, u64 Size, addr Buffer);
	u64 (*FreePool)(addr Buffer);
	ptr CreateEvent;
	ptr SetTimer;
	u64 (*WaitForEvent)(u64 EventNumber, addr Buffer, u64ptr Index);
	ptr SignalEvent;
	ptr CloseEvent;
	ptr CheckEvent;
	ptr InstallProtocolInterface;
	ptr ReinstallProtocolInterface;
	ptr UninstallProtocolInterface;
	u64 (*HandleProtocol)(ptr Handle, efiGuid* Protocol, addr Interface);
	ptr Reserved;
	ptr RegisterProtocolNotify;
	ptr LocateHandle;
	ptr LocateDevicePath;
	ptr InstallConfigurationTable;
	ptr LoadImage;
	ptr StartImage;
	ptr Exit;
	ptr UnloadImage;
	u64 (*ExitBootServices)(efiImageHandle* ImageHandle, u64 MapKey);
	ptr GetNextMonotonicCount;
	u64 (*Stall)(u64 MicroSeconds);
	u64 (*SetWatchdogTimer) (u64 Timeout, u64 Code, u64 DataSize, u16ptr Data);
	ptr ConnectController;
	ptr DisconnectController;
	ptr OpenProtocol;
	ptr CloseProtocol;
	ptr OpenProtocolInformation;
	ptr ProtocolsPerHandle;
	ptr LocateHandleBuffer;
	u64 (*LocateProtocol)(efiGuid* Protocol, ptr Registration, addr Interface);
	ptr InstallMultipleProtocolInterfaces;
	ptr UninstallMultipleProtocolInterfaces;
	ptr CalculateCRC32;
	nul (*CopyMem)(ptr Dest, ptr Src, u64 Length);
	nul (*SetMem)(ptr Buffer, u64 Size, u8 Value);
} efiBootServices;

typedef struct efiSystemTable {
	efiTableHeader* Header;
	u16* FirmwareVendor;
	u32 FirmwareRevision;

	ptr ConsoleInHandle;
	efiSimpleTextInput* ConIn;

	ptr ConsoleOutHandle;
	efiSimpleTextOutput* ConOut;

	ptr StandardErrorHandle;
	efiSimpleTextOutput* StdErr;

	efiRuntimeServices* RuntimeServices;
	efiBootServices* BootServices;

	u64 NumberOfTableEntries;
	
	ptr ConfigurationTable;
} efiSystemTable;

typedef struct efiGraphicsOutputInfo {
	u32 Version;
	u32 HorizontalResolution;
	u32 VerticalResolution;
	u32 PixelFormat;
	u32 RedMask;
	u32 GreenMask;
	u32 BlueMask;
	u32 ReservedMask;
	u32 PixelsPerScanLine;
} efiGraphicsOutputInfo;

typedef struct efiGraphicsOutputMode {
	u32 MaxMode;
	u32 Mode;
	efiGraphicsOutputInfo* Info;
	u64 SizeOfInfo;
	u64 FrameBufferBase;
	u64 FrameBufferSize;
} efiGraphicsOutputMode;

typedef struct efiGraphicsOutput {
	u64 (*QueryMode)(struct efiGraphicsOutput* This, u32 ModeNumber, u64ptr SizeOfInfo, efiGraphicsOutputInfo** Info);
	u64 (*SetMode)(struct efiGraphicsOutput* This, u32 ModeNumber);
	u64 (*Blt)(struct efiGraphicsOutput* This, ptr BltBuffer, u32 BltOperation, u64 SourceX, u64 SourceY, u64 DestX, u64 DestY, u64 Width, u64 Height, u64 Delta);
	efiGraphicsOutputMode* Mode;
} efiGraphicsOutput;

typedef struct efiLoadedImage {
	u32 Revision;
	void* ParentHandle;
	efiSystemTable* SystemTable;
	void* DeviceHandle;
	void* FilePath;
	void* Reserved;
	u32 LoadOptionsSize;
	void* LoadOptions;
	void* ImageBase;
	u64 ImageSize;
	u32 ImageCodeType;
	u32 ImageDataType;
	void* Unload;
} efiLoadedImage;

typedef struct efiFile {
	u64 Revision;																									// 0x00
	u64 (*Open)(struct efiFile* This, struct efiFile** NewHandle, u16ptr FileName, u64 OpenMode, u64 Attributes);	// 0x08
	u64 (*Close)(struct efiFile* This);																				// 0x10
	u64 (*Delete)(struct efiFile* This);																			// 0x18
	u64 (*Read)(struct efiFile* This, u64ptr BufferSize, ptr Buffer);												// 0x20
	u64 (*Write)(struct efiFile* This, u64ptr BufferSize, ptr Buffer);												// 0x28
	u64 (*GetPosition)(struct efiFile* This, u64ptr Position);														// 0x30
	u64 (*SetPosition)(struct efiFile* This, u64 Position);															// 0x38
	u64 (*GetInfo)(struct efiFile* This, efiGuid* InfoType, u64ptr BufferSize, ptr Buffer);							// 0x40
	u64 (*SetInfo)(struct efiFile* This, efiGuid* InfoType, u64 BufferSize, ptr Buffer);							// 0x48
	u64 (*Flush)(struct efiFile* This);
} efiFile;

typedef struct efiSimpleFileSystem {
	u64 Revision;
	u64 (*OpenVolume)(struct efiSimpleFileSystem* This, struct efiFile** Root);

} efiSimpleFileSystem;

typedef struct EFI {
	efiSystemTable* SystemTable;
	efiImageHandle* ImageHandle;

	efiGraphicsOutput* GraphicsOutput;
	efiLoadedImage* LoadedImage;
} EFI;

#endif
