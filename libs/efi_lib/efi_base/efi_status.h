
// =============== Status codes =============

#pragma once
#include "efi_types.h"      // more than needed but it should be ok


#define  EFI_SUCCESS                 (EFI_STATUS) 0

// warnings (high bit = 0)
#define  EFI_WARN_UNKNOWN_GLYPH      (EFI_STATUS) 1
#define  EFI_WARN_DELETE_FAILURE     (EFI_STATUS) 2
#define  EFI_WARN_WRITE_FAILURE      (EFI_STATUS) 3
#define  EFI_WARN_BUFFER_TOO_SMALL   (EFI_STATUS) 4
#define  EFI_WARN_STALE_DATA         (EFI_STATUS) 5
#define  EFI_WARN_FILE_SYSTEM        (EFI_STATUS) 6
#define  EFI_WARN_RESET_REQUIRED     (EFI_STATUS) 7



// errors (their high bit is 1)

#define error_code(n) ( 1ULL << 63 | n )  // this macro sets the highest bit to 1 to show it is an error

#define  EFI_LOAD_ERROR              (EFI_STATUS) error_code(1)
#define  EFI_INVALID_PARAMETER       (EFI_STATUS) error_code(2)
#define  EFI_UNSUPPORTED             (EFI_STATUS) error_code(3)
#define  EFI_BAD_BUFFER_SIZE         (EFI_STATUS) error_code(4)
#define  EFI_BUFFER_TOO_SMALL        (EFI_STATUS) error_code(5)
#define  EFI_NOT_READY               (EFI_STATUS) error_code(6)
#define  EFI_DEVICE_ERROR            (EFI_STATUS) error_code(7)
#define  EFI_WRITE_PROTECTED         (EFI_STATUS) error_code(8)
#define  EFI_OUT_OF_RESOURCES        (EFI_STATUS) error_code(9)
#define  EFI_VOLUME_CORRUPTED        (EFI_STATUS) error_code(10)
#define  EFI_VOLUME_FULL             (EFI_STATUS) error_code(11)
#define  EFI_NO_MEDIA                (EFI_STATUS) error_code(12)
#define  EFI_MEDIA_CHANGED           (EFI_STATUS) error_code(13)
#define  EFI_NOT_FOUND               (EFI_STATUS) error_code(14)
#define  EFI_ACCESS_DENIED           (EFI_STATUS) error_code(15)
#define  EFI_NO_RESPONSE             (EFI_STATUS) error_code(16)
#define  EFI_NO_MAPPING              (EFI_STATUS) error_code(17)       
#define  EFI_TIMEOUT                 (EFI_STATUS) error_code(18)   
#define  EFI_NOT_STARTED             (EFI_STATUS) error_code(19)       
#define  EFI_ALREADY_STARTED         (EFI_STATUS) error_code(20)           
#define  EFI_ABORTED                 (EFI_STATUS) error_code(21)   
#define  EFI_ICMP_ERROR              (EFI_STATUS) error_code(22)       
#define  EFI_TFTP_ERROR              (EFI_STATUS) error_code(23)       
#define  EFI_PROTOCOL_ERROR          (EFI_STATUS) error_code(24)           
#define  EFI_INCOMPATIBLE_VERSION    (EFI_STATUS) error_code(25)                   
#define  EFI_SECURITY_VIOLATION      (EFI_STATUS) error_code(26)
#define  EFI_CRC_ERROR               (EFI_STATUS) error_code(27)
#define  EFI_END_OF_MEDIA            (EFI_STATUS) error_code(28)      // where is 29 and 30 the spec table just skipped them
#define  EFI_END_OF_FILE             (EFI_STATUS) error_code(31)
#define  EFI_INVALID_LANGUAGE        (EFI_STATUS) error_code(32)
#define  EFI_COMPROMISED_DATA        (EFI_STATUS) error_code(33)
#define  EFI_IP_ADDRESS_CONFLICT     (EFI_STATUS) error_code(34)
#define  EFI_HTTP_ERROR              (EFI_STATUS) error_code(35)     

// i did include more than needed but i mean it doesn't matter at this point

/*
    i had to change the way i defined these since the way i did it is wrong?
    i don't really get it but i will try figuring out why
*/