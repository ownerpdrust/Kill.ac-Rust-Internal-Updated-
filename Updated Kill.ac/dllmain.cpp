#include "pch.h"
#include <fstream>

struct region_t {
    uint64_t m_address;
    size_t m_size;
};

std::vector< region_t > region_buffer{ };

extern "C" {
#pragma const_seg( ".CRT$XCA" )
    const _PVFV g_xc_a[ ] = { 0 };

#pragma const_seg( ".CRT$XCZ" )
    const _PVFV g_xc_z[ ] = { 0 };
};

void SetupGlobalShit( const _PVFV* begin, const _PVFV* end )
{
    while ( begin < end )
    {
        if ( auto fn = *++begin )
        {
            fn( );
        }
    }
}

void* memcpy_rebuild( void* destination, const void* source, std::size_t size ) {
    const auto dst = static_cast< std::uint8_t* >( destination );
    const auto src = static_cast< const std::uint8_t* >( source );

    __movsb( dst, src, size );
    return destination;
}

DWORD WINAPI EntryPoint( LPVOID )
{
    // Sleep( 35000 );

    safe_memcpy = memcpy_rebuild;

    AllocConsole( );
    g_console = CreateFileA( "CONOUT$", GENERIC_WRITE, FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr );
    ConsolePrint( "console ready\n" );

    uwd_engine::gwd_nigger.init_unity( );

    detail::g_uwd_caller = new uwd_engine::uwd_builder( );
    detail::g_uwd_caller->init( );

    detail::g_uwd_caller_unity = new uwd_engine::uwd_builder( );
    detail::g_uwd_caller_unity->init_unity( );

    SetupGlobalShit( g_xc_a, g_xc_z );
    Core::Init( );

    return 0;
}

DWORD GetModuleSize( DWORD64 base )
{

    IMAGE_DOS_HEADER dos_header = { 0 };
    IMAGE_NT_HEADERS nt_headers = { 0 };
    if ( !base )
        return -1;
    dos_header = *( IMAGE_DOS_HEADER* )base;
    nt_headers = *( IMAGE_NT_HEADERS* )( base + dos_header.e_lfanew );
    return nt_headers.OptionalHeader.SizeOfImage;
}
typedef struct
{
    DWORD64 dwEP;
    void* pParam;
} CALL_MYFUNCTION, * PCALL_MYFUNCTION;
typedef DWORD( *_Function )( VOID* p );

PVOID WINAPI HookFunctionThread( PCALL_MYFUNCTION pCMF )
{
    if ( pCMF != NULL && pCMF->dwEP != NULL )
    {
        _Function Function = ( _Function )pCMF->dwEP;
        Function( pCMF->pParam );
    }
    return NULL;
}

HANDLE HookCreateThread( LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, LPDWORD lpThreadId )
{
    HMODULE hNtDll = GetModuleHandleA( "ntdll.dll" );
    if ( hNtDll )
    {
        DWORD dwImageSize = GetModuleSize( ( DWORD64 )hNtDll );
        BYTE* pMemoryData = ( BYTE* )hNtDll + dwImageSize - 0x400;

        if ( pMemoryData )
        {
            DWORD dwProtect;
            VirtualProtect( ( LPVOID )pMemoryData, ( SIZE_T )0x100, ( DWORD )PAGE_EXECUTE_READWRITE, &dwProtect );
            CALL_MYFUNCTION* pCMF = ( CALL_MYFUNCTION* )VirtualAlloc( ( LPVOID )0x00, ( SIZE_T )0x100, ( DWORD )MEM_COMMIT | ( DWORD )MEM_RESERVE, ( DWORD )PAGE_EXECUTE_READWRITE );
            pCMF->dwEP = ( DWORD64 )( lpStartAddress );
            pCMF->pParam = lpParameter;
            memcpy( ( void* )pMemoryData, ( void const* )HookFunctionThread, ( size_t )0x100 );
            HANDLE hHandle = CreateRemoteThread( GetCurrentProcess( ), ( LPSECURITY_ATTRIBUTES )NULL, ( SIZE_T )0, ( LPTHREAD_START_ROUTINE )pMemoryData, ( LPVOID )pCMF, ( DWORD )NULL, lpThreadId );
            return hHandle;
        }
    }
    return 0;
}

BOOL __stdcall DllMain( HMODULE mod, DWORD reason, LPVOID reserved )
{
    if ( reason == DLL_PROCESS_ATTACH )
    {
        DisableThreadLibraryCalls( mod );

        DWORD tid = 0;
        HookCreateThread( ( LPTHREAD_START_ROUTINE )EntryPoint, nullptr, &tid );
    }

    return TRUE;
}