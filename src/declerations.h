#ifndef DECLERATIONS
#define DECLERATIONS

extern void* EFISysemTable;
extern void* EFIImageHandle;

typedef signed char				i8;
typedef unsigned char			u8;
typedef signed short int		i16;
typedef unsigned short int		u16;
typedef signed int				i32;
typedef unsigned int			u32;
typedef signed long long int	i64;
typedef unsigned long long int	u64;


typedef void*		ptr;
typedef i8*			i8ptr;
typedef u8*			u8ptr;
typedef i16*		i16ptr;
typedef u16*		u16ptr;
typedef i32*		i32ptr;
typedef u32*		u32ptr;
typedef i64*		i64ptr;
typedef u64*		u64ptr;

typedef ptr			addr;
typedef i8ptr*		i8addr;
typedef u8ptr*		u8addr;
typedef i16ptr*		i16addr;
typedef u16ptr*		u16addr;
typedef i32ptr*		i32addr;
typedef u32ptr*		u32addr;
typedef i64ptr*		i64addr;
typedef u64ptr*		u64addr;

typedef addr*		addrPtr;
typedef i8addr*		i8addrPtr;
typedef u8addr*		u8addrPtr;
typedef i16addr*	i16addrPtr;
typedef u16addr*	u16addrPtr;
typedef i32addr*	i32addrPtr;
typedef u32addr*	u32addrPtr;
typedef i64addr*	i64addrPtr;
typedef u64addr*	u64addrPtr;

static ptr Get() {
	
}

typedef struct efiSystemTable {
	u16* FirmwareVendor;
	u32 FirmwareRevision;

	ptr ConsoleInHandle;
	ptr _ConIn;

	ptr _ConsoleOutHandle;
	ptr _ConOut;

	ptr _StandardErrorHandle;
	ptr _StdErr;

	ptr _RuntimeServices;
	ptr _BootServices;

	u64 _NumberOfTableEntries;
	
	ptr _ConfigurationTable;

	struct ConsoleInHandle {
		ptr (*get)() = &Get();
	};

} efiSystemTable;

typedef struct efiImageHandle {
	ptr Handle = 0;
} efiImageHandle;

#endif
