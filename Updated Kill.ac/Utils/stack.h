#pragma once

#include <vector>
#include <map>

//
//class c_safe
//{
//
//    uintptr_t m_safe_gadget_addr = 0;
//    uintptr_t m_sys_gadget_addr = 0;
//    uint32_t m_bad_index = std::numeric_limits< uint32_t >::max();
//
//public:
//    __forceinline bool initialize()
//    {
//
//        auto unity = LI_MODULE(("UnityPlayer.dll")).get();
//
//        m_safe_gadget_addr =
//            (uintptr_t)Memory::IDAScan((void*)unity, _("48 8B CF FF D3"));
//           /* pe::get_image(HASH("unityplayer"))
//            ? memory::scan_image_section(HASH("unityplayer"), HASH(".text"), _("48 8B CF FF D3")).as()
//            : memory::scan_image_section(hash_t(0), HASH(".text"), _("48 8B CF FF D3")).as();*/
//
//        if (!(m_safe_gadget_addr))
//            return false;
//
//        //auto nt_allocate_virtual_memory = pe::get_procedure< uintptr_t >(HASH("NtAllocateVirtualMemory"));
//        //if (!(nt_allocate_virtual_memory))
//        //    return false;
//
//        //m_sys_gadget_addr = nt_allocate_virtual_memory + 0x12;
//
//        return true;
//    }
//
//    template < typename result_t, class T, typename... args_t >
//    __forceinline result_t call22(const T& procedure, args_t... args_pack)
//    {
//        if (!(procedure))
//            return result_t();
//
//        const auto fn = _call< result_t(*)(args_t...) >(reinterpret_cast<uintptr_t>(procedure));
//        return fn(args_pack...);
//    }
//
//    template < typename result_t, class T, typename... args_t >
//    __forceinline result_t call(const T& procedure, args_t... args_pack)
//    {
//        // Check if the procedure is valid.
//        if (!procedure)
//            return result_t();
//
//        // Explicitly cast the procedure to the desired function pointer type.
//        using FunctionPointer = result_t(*)(args_t...);
//        auto functionPointer = reinterpret_cast<FunctionPointer>(procedure);
//
//        // Generate function information using the function pointer.
//        auto func_info = detail::g_uwd_caller->generate(functionPointer);
//
//        // Call the function through the generated function information.
//        return detail::g_uwd_caller->call<result_t>(&func_info, args_pack...);
//    }
//
//    template <typename result_t, class T, typename... args_t>
//    __forceinline result_t call32(const T& procedure, args_t... args_pack)
//    {
//        // Check if the procedure is valid.
//        if (!procedure)
//            return result_t();
//
//        // Explicitly cast the procedure to the desired function pointer type.
//        using FunctionPointer = result_t(*)(args_t...);
//        auto functionPointer = reinterpret_cast<FunctionPointer>(procedure);
//
//        // Generate function information using the function pointer.
//        auto func_info = detail::g_uwd_caller->generate(functionPointer);
//
//        // Call the function through the generated function information.
//        return detail::g_uwd_caller->call<result_t>(&func_info, args_pack...);
//    }
//
//
//    template < typename _fn, class T >
//    __forceinline _fn call_fn(const T& procedure)
//    {
//        const auto fn = _call< _fn >(uintptr_t(procedure));
//        return fn;
//    }
//
//private:
//    template < class T >
//    __forceinline T _call2(uintptr_t procedure)
//    {
//        //#ifndef DEBUG
//      ////  __writegsqword(0x130, procedure);
//       // __writegsqword(0x128, m_safe_gadget_addr);
//      //  return T(reinterpret_cast<uintptr_t>(&safe_call_stub));
//        return T(procedure);
//        //#endif
//    }
//
//    template < class T >
//    __forceinline T _call(uintptr_t procedure)
//    {
//        //#ifndef DEBUG
//       /*__writegsqword(0x130, procedure);
//        __writegsqword(0x128, m_safe_gadget_addr);
//        return T(reinterpret_cast<uintptr_t>(&safe_call_stub));*/
//        return T(procedure);
// //#endif
//    }
//};
//
//inline c_safe safe;
