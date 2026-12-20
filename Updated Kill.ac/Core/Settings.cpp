#include "pch.h"

void Settings::manager::read_config()
{
    config.read();
}

void Settings::manager::write_config()
{
    config.write();
}

void Settings::manager::load()
{
    read_config();

    for (auto&& item : config_items)
        item->read();
}

void Settings::manager::save()
{
   // MessageBoxA(0, std::to_string(config_items.size()).c_str(), "config_items", MB_ICONINFORMATION);

    //Log("\n config_items - %d", config_items.size());
    for (auto&& item : config_items)
        item->save();

    write_config();
}

void Settings::manager::autosave()
{
    for (auto&& item : config_items)
        item->save();

    if (config.is_stale())
    {
        write_config();
        // TRACE("config autosave successful");
    }
}

class FileSystem {
public:

    static void CreateDirectory_(const char* path)
    {
        using FunctionPointer = void(*)(UnityString*);
        static auto functionPointer = reinterpret_cast<FunctionPointer>(Unity6::ResolveNamed<FunctionPointer>(_("FileSystem"), _("System.IO"), _("CreateDirectory"), { _("String") }));

        static auto func_info = detail::g_uwd_caller->generate(functionPointer);
        return detail::g_uwd_caller->call<void >(&func_info, UnityString::New(path));
    }

    static bool DirectoryExists_(const char* path)
    {
        using FunctionPointer = int(*)(UnityString*);
        static auto functionPointer = reinterpret_cast<FunctionPointer>(Unity6::ResolveNamed<FunctionPointer>(_("FileSystem"), _("System.IO"), _("DirectoryExists"), { _("String") }));

        static auto func_info = detail::g_uwd_caller->generate(functionPointer);
        auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, UnityString::New(path));
        unsigned char result = (unsigned char)(aaaaa & 0xFF);

        return result;
    }
};

void Settings::manager::init()
{

    std::string path;

    if (!FileSystem::DirectoryExists_(_("C:\\kill"))) 
    {
        FileSystem::CreateDirectory_(_("C:\\kill"));
    }

#ifndef DEBUG
    path = format_safe(_("C:\\kill\\config.bin"));
#else
    path = format_safe(_("C:\\kill\\config.bin"));
#endif

    config = rconfig(path);
}