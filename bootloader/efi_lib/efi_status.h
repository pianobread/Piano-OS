#pragma once
#define error_code(n) ( 1ULL << 63 | n )  // what a weird syntax to be honest the ULL means unsigned long long

typedef enum {
    EFI_SUCCESS                =   0,

    // warnings (high bit = 0)
    EFI_WARN_UNKNOWN_GLYPH     =   1,
    EFI_WARN_DELETE_FAILURE    =   2,
    EFI_WARN_WRITE_FAILURE     =   3,
    EFI_WARN_BUFFER_TOO_SMALL  =   4,
    EFI_WARN_STALE_DATA        =   5,
    EFI_WARN_FILE_SYSTEM       =   6,
    EFI_WARN_RESET_REQUIRED    =   7,

    // errors (their high bit is is 1)
    EFI_LOAD_ERROR             = error_code(1),
    EFI_INVALID_PARAMETER      = error_code(2),
    EFI_UNSUPPORTED            = error_code(3),
    EFI_BAD_BUFFER_SIZE        = error_code(4),
    EFI_BUFFER_TOO_SMALL       = error_code(5),
    EFI_NOT_READY              = error_code(6),
    EFI_DEVICE_ERROR           = error_code(7),
    EFI_WRITE_PROTECTED        = error_code(8),
    EFI_OUT_OF_RESOURCES       = error_code(9),
    EFI_VOLUME_CORRUPTED       = error_code(10), 
    EFI_VOLUME_FULL            = error_code(11), 
    EFI_NO_MEDIA               = error_code(12), 
    EFI_MEDIA_CHANGED          = error_code(13), 
    EFI_NOT_FOUND              = error_code(14), 
    EFI_ACCESS_DENIED          = error_code(15), 
    EFI_NO_RESPONSE            = error_code(16), 
    EFI_NO_MAPPING             = error_code(17),        
    EFI_TIMEOUT                = error_code(18),    
    EFI_NOT_STARTED            = error_code(19),        
    EFI_ALREADY_STARTED        = error_code(20),            
    EFI_ABORTED                = error_code(21),    
    EFI_ICMP_ERROR             = error_code(22),        
    EFI_TFTP_ERROR             = error_code(23),        
    EFI_PROTOCOL_ERROR         = error_code(24),            
    EFI_INCOMPATIBLE_VERSION   = error_code(25),                    
    EFI_SECURITY_VIOLATION     = error_code(26), 
    EFI_CRC_ERROR              = error_code(27), 
    EFI_END_OF_MEDIA           = error_code(28),       // where is 29 and 30 the spec table just skipped them
    EFI_END_OF_FILE            = error_code(31), 
    EFI_INVALID_LANGUAGE       = error_code(32), 
    EFI_COMPROMISED_DATA       = error_code(33), 
    EFI_IP_ADDRESS_CONFLICT    = error_code(34), 
    EFI_HTTP_ERROR             = error_code(35), 

} EFI_STATUS;