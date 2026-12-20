#pragma once
#include <string>
#include <vector>
#include "../Renderer/Menu/key_inputs.h"
class File {
public:
    static bool Exists(const char* file);
    static void Delete(const char* file);
    static il2cppArray<unsigned char>* ReadAllBytes(const char* path);

    static void WriteAllBytes(const char* path, il2cppArray<unsigned char>* bytes);
};
class rconfig {
public:
    rconfig() = default;
    rconfig(std::string file_path);

    void read();
    void write();

    bool is_stale();

    template<typename T>
    T get(std::string name, T def);

    template<typename T>
    void set(std::string name, T value);

private:
    std::string get_record(uint32_t hash);
    void set_record(uint32_t hash, std::string value);

    uint32_t get_config_hash();

    std::string path;
    std::string cfg;
    uint32_t last_hash;
};

// Add template declaration in the header if you use templates
template<>
bool rconfig::get(std::string name, bool def);
template<>
int rconfig::get(std::string name, int def);
template<>
float rconfig::get(std::string name, float def);
template<>
std::string rconfig::get(std::string name, std::string def);
template<>
TKO rconfig::get(std::string name, TKO def);

template<>
CColor rconfig::get(std::string name, CColor def);

template<>
void rconfig::set(std::string name, bool value);
template<>
void rconfig::set(std::string name, int value);
template<>
void rconfig::set(std::string name, float value);
template<>
void rconfig::set(std::string name, std::string value);

template<>
void rconfig::set(std::string name, TKO value);

template<>
void rconfig::set(std::string name, CColor value);