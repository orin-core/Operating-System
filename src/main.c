#include "declerations.h"

int Main() {
	EFI efi = {.SystemTable = EFISystemTable, .ImageHandle = EFIImageHandle};
	
	u16ptr Message = (u16ptr)"Hello...."+10;

	while (true) {
		efi.SystemTable->ConOut->OutputString(efi.SystemTable->ConOut, Message);
	}

	return 0;
}
