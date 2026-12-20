#include "pch.h"

il2cppArray<unsigned char>* File::ReadAllBytes(const char* path)
{
    using FunctionPointer = il2cppArray<unsigned char>* (*)(UnityString*);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(Unity6::ResolveNamed<FunctionPointer>(_("File"), _("System.IO"), _("ReadAllBytes"), { _("String") }));

    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
    return detail::g_uwd_caller->call<il2cppArray<unsigned char>* >(&func_info, UnityString::New(path));
}

void File::WriteAllBytes(const char* path, il2cppArray<unsigned char>* bytes)
{

    using FunctionPointer = void(*)(UnityString*, il2cppArray<unsigned char>*);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(Unity6::ResolveNamed<FunctionPointer>(_("File"), _("System.IO"), _("InternalWriteAllBytes"), { _("String"), _("Byte") }));

    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
    return detail::g_uwd_caller->call<void >(&func_info, UnityString::New(path), bytes);
}

bool File::Exists(const char* file)
{
    using FunctionPointer = int(*)(UnityString*);
    static auto functionPointer = reinterpret_cast<FunctionPointer>(Unity6::ResolveNamed<FunctionPointer>(_("File"), _("System.IO"), _("Exists"), { _("String") }));

    static auto func_info = detail::g_uwd_caller->generate(functionPointer);
    auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, UnityString::New(file));
    unsigned char result = (unsigned char)(aaaaa & 0xFF);

    return result;
}

const unsigned char xor_key = 0x10F;

void xor_buffer(il2cppArray<unsigned char>* arr, unsigned char key)
{
    if (!arr || !arr->GetData())
        return;

    for (uintptr_t i = 0; i < arr->m_uMaxLength; ++i)
    {
        unsigned char value = arr->ReadAt(i);
        arr->WriteAt(i, value ^ key);
    }
}
std::vector<std::string> split_string(const std::string& str, const std::string& delimiter)
{
    std::vector<std::string> strings;

    std::string::size_type pos = 0;
    std::string::size_type prev = 0;
    while ((pos = str.find(delimiter, prev)) != std::string::npos)
    {
        strings.push_back(str.substr(prev, pos - prev));
        prev = pos + 1;
    }

    strings.push_back(str.substr(prev));

    return strings;
}

rconfig::rconfig(std::string file_path)
{
    this->path = file_path;

    this->read();
}

void rconfig::read()
{

    if (!File::Exists(path.c_str()))
        return;

    auto byteArray = File::ReadAllBytes(path.c_str());

    if (!byteArray)
        return;

    // XOR decrypt the buffer in-place using your key
    //xor_buffer(byteArray, xor_key);  // use the key you decided on

    // Now copy decrypted data to your internal string buffer
    auto length = byteArray->m_uMaxLength;
    char* rawBytes = reinterpret_cast<char*>(byteArray->GetData());

    cfg.assign(rawBytes, rawBytes + length);

    last_hash = this->get_config_hash();
    /*
    auto file = (fopen)(path.c_str(), _("r"));
    if (!file)
        return;

    (fseek)(file, 0, SEEK_END);
    auto file_size = (ftell)(file);
    (fseek)(file, 0, SEEK_SET);

    if (file_size <= 0)
    {
        (fclose)(file);
        return;
    }

    std::unique_ptr<char[]> buff(new char[file_size]);
    size_t bytes_read = (fread)(buff.get(), 1, file_size, file);
    (fclose)(file);

    if (bytes_read != static_cast<size_t>(file_size))
        return;

    cfg.assign(buff.get(), buff.get() + bytes_read);

    last_hash = this->get_config_hash();*/
}

il2cppArray<unsigned char>* CreateByteArrayFromBuffer(const char* data, size_t size)
{
    // Get the byte[] class type from il2cpp

    il2cppArray<unsigned char>* managedArray = (il2cppArray<unsigned char>*)detail::new_array(il2cpp::FindClass(_("Byte"), _("System")), size);

    // Allocate managed array of given size
    if (!managedArray)
        return nullptr;

    // Copy data into managed array
    safe_memcpy((void*)managedArray->GetData(), data, size);

    return managedArray;
}

void rconfig::write()
{
    il2cppArray<unsigned char>* byteArray = CreateByteArrayFromBuffer(cfg.c_str(), cfg.size());
    if (!byteArray)
        return;

    // XOR encrypt the buffer before writing
    //xor_buffer(byteArray, xor_key);

    // Write encrypted bytes to disk
    File::WriteAllBytes(path.c_str(), byteArray);
}

bool rconfig::is_stale()
{
    auto current_hash = this->get_config_hash(),
        _last_hash = last_hash;
    last_hash = current_hash;

    return _last_hash != current_hash;
}

unsigned long __cdecl strtoul_(const char* str, char** endptr, int base)
{
    volatile const char* s = str;
    volatile unsigned long acc;
    volatile int c;
    volatile unsigned long cutoff;
    volatile int neg = 0, any, cutlim;

    do
    {
        c = *s++;
    } while (isspace(c));
    if (c == '-')
    {
        neg = 1;
        c = *s++;
    }
    else if (c == '+')
        c = *s++;
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X'))
    {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;
    cutoff = (unsigned long)ULONG_MAX / (unsigned long)base;
    cutlim = (unsigned long)ULONG_MAX % (unsigned long)base;
    for (acc = 0, any = 0;; c = *s++)
    {
        if (isdigit(c))
            c -= '0';
        else if (constant::is_alpha(c))
            c -= constant::is_upper(c) ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (c >= base)
            break;
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim))
            any = -1;
        else
        {
            any = 1;
            acc *= base;
            acc += c;
        }
    }
    if (any < 0)
    {
        acc = ULONG_MAX;
    }
    else if (neg)
        acc = -(long)acc;
    if (endptr != 0)
        *endptr = (char*)(any ? s - 1 : str);
    return (acc);
}

unsigned long __cdecl stoul_(const std::string& _Str, size_t* _Idx = nullptr, int _Base = 10)
{
    const char* _Ptr = _Str.c_str();
    char* _Eptr;
    const unsigned long _Ans = strtoul_(_Ptr, &_Eptr, _Base);

    if (_Idx)
    {
        *_Idx = static_cast<size_t>(_Eptr - _Ptr);
    }

    return _Ans;
}


std::string rconfig::get_record(uint32_t hash)
{
    auto records = split_string(cfg, _("\n"));

    for (auto& record : records)
    {
        auto split_record = split_string(record, _("="));
        if (split_record.size() != 2)
            continue;

        auto current_hash = stoul_(split_record[0]);
        if (current_hash != hash)
            continue;

        return split_record[1];
    }

    return "";
}



void rconfig::set_record(uint32_t hash, std::string value)
{
    auto records = split_string(cfg, _("\n"));

    bool record_found = false;
    for (auto& record : records)
    {
        auto split_record = split_string(record, _("="));
        if (split_record.size() != 2)
            continue;

        auto current_hash = stoul_(split_record[0]);
        if (current_hash != hash)
            continue;

        record = std::to_string(hash) + _("=") + value;

        record_found = true;
        break;
    }

    if (!record_found)
        records.emplace_back(std::to_string(hash) + _("=") + value);

    cfg = records[0];
    for (auto it = records.begin() + 1; it != records.end(); ++it)
    {
        cfg += '\n' + *it;
    }
}

uint32_t rconfig::get_config_hash()
{
    return HASH_RUNTIME(this->cfg.c_str());
}

template<>
float rconfig::get(std::string name, float def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);
    if (record.size() == 0)
        return def;

    return std::atof(record.c_str());
}

template<>
void rconfig::set(std::string name, float value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    this->set_record(name_hash, std::to_string(value));
}

template<>
int rconfig::get(std::string name, int def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);
    if (record.size() == 0)
        return def;

    return std::atoi(record.c_str());
}

template<>
void rconfig::set(std::string name, int value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    this->set_record(name_hash, std::to_string(value));
}

template<>
bool rconfig::get(std::string name, bool def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);
    if (record.size() == 0)
        return def;

    return record == _("true");
}

template<>
void rconfig::set(std::string name, bool value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    this->set_record(name_hash, value ? _("true") : _("false"));
}

template<>
std::wstring rconfig::get(std::string name, std::wstring def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);
    if (record.size() == 0)
        return def;

    return std::wstring(record.begin(), record.end());
}

template<>
void rconfig::set(std::string name, std::wstring value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    this->set_record(name_hash, std::string(value.begin(), value.end()));
}

template<>
std::string rconfig::get(std::string name, std::string def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);
    if (record.size() == 0)
        return def;

    return record;
}

template<>
void rconfig::set(std::string name, std::string value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    this->set_record(name_hash, value);
}

template<>
std::vector<float> rconfig::get(std::string name, std::vector<float> def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);
    if (record.size() == 0)
        return def;

    auto split_record = split_string(record, _(";"));
    if (split_record.size() != def.size())
        return def;

    std::vector<float> result{};
    for (auto& value : split_record)
        result.emplace_back(std::atof(value.c_str()));

    return result;
}

template<>
void rconfig::set(std::string name, std::vector<float> value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    std::string record = std::to_string(value[0]);
    for (auto it = value.begin() + 1; it != value.end(); ++it)
    {
        record += ';' + std::to_string(*it);
    }

    this->set_record(name_hash, record);
}

template<>
std::vector<int> rconfig::get(std::string name, std::vector<int> def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);
    if (record.size() == 0)
        return def;

    auto split_record = split_string(record, _(";"));
    if (split_record.size() != def.size())
        return def;

    std::vector<int> result{};
    for (auto& value : split_record)
        result.emplace_back(std::atoi(value.c_str()));

    return result;
}

template<>
CColor rconfig::get(std::string name, CColor def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);
    if (record.size() == 0)
        return def;

    auto split_record = split_string(record, _(";"));
    if (split_record.size() != 4)
        return def;

    CColor result;
    result.r = std::atof(split_record[0].c_str());
    result.g = std::atof(split_record[1].c_str());
    result.b = std::atof(split_record[2].c_str());
    result.a = std::atof(split_record[3].c_str());

    return result;
}

template<>
void rconfig::set(std::string name, CColor value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    std::string record = std::to_string(value.r) + ';' +
        std::to_string(value.g) + ';' +
        std::to_string(value.b) + ';' +
        std::to_string(value.a);

    this->set_record(name_hash, record);
}

template<>
void rconfig::set(std::string name, std::vector<int> value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    std::string record = std::to_string(value[0]);
    for (auto it = value.begin() + 1; it != value.end(); ++it)
    {
        record += ';' + std::to_string(*it);
    }

    this->set_record(name_hash, record);
}

template<>
std::vector<unsigned int> rconfig::get(std::string name, std::vector<unsigned int> def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);

    if (record.size() == 0)
        return def;

    if (record == _("EMPTY"))
        return {};

    auto split_record = split_string(record, _(";"));

    std::vector<unsigned int> result{};
    for (auto& value : split_record)
        result.emplace_back(stoul_(value));

    return result;
}

template<>
void rconfig::set(std::string name, std::vector<unsigned long> value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    if (value.empty()) {
        // Handle the empty vector case, if necessary
        // Example: set an empty record or throw an exception
        this->set_record(name_hash, "");
        return;
    }

    std::string record = std::to_string(value[0]);
    for (auto it = value.begin() + 1; it != value.end(); ++it)
    {
        record += ';' + std::to_string(*it);
    }

    this->set_record(name_hash, record);
}

template<>
std::vector<unsigned long> rconfig::get(std::string name, std::vector<unsigned long> def)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);

    if (record.size() == 0)
        return def;

    if (record == _("EMPTY"))
        return {};

    auto split_record = split_string(record, _(";"));

    std::vector<unsigned long> result{};
    for (auto& value : split_record)
        result.emplace_back(stoul_(value));

    return result;
}

template<>
void rconfig::set(std::string name, std::vector<unsigned int> value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    std::string record;
    if (value.empty())
        record = _("EMPTY");
    else
        record = std::to_string(value[0]);
    for (auto it = value.begin() + 1; it != value.end(); ++it)
    {
        record += ';' + std::to_string(*it);
    }

    // set record
    this->set_record(name_hash, record);
}


int my_stoi(const std::string& str, size_t* idx = nullptr, int base = 10) {
    const char* s = str.c_str();
    size_t i = 0;
    int result = 0;
    bool negative = false;

    // Skip whitespace
    while (isspace(s[i])) i++;

    // Handle sign
    if (s[i] == '-') {
        negative = true;
        i++;
    }
    else if (s[i] == '+') {
        i++;
    }

    // Convert digits
    while (s[i]) {
        char c = s[i];
        int digit = -1;

        if (c >= '0' && c <= '9')
            digit = c - '0';
        else if (c >= 'a' && c <= 'f')
            digit = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'F')
            digit = 10 + (c - 'A');
        else
            break;

        if (digit >= base)
            break;

        result = result * base + digit;
        i++;
    }

    if (idx)
        *idx = i;

    return negative ? -result : result;
}

template<>
TKO rconfig::get(std::string name, TKO def) {
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    auto record = this->get_record(name_hash);

    if (record.empty() || record == _("EMPTY"))
        return def;

    int key_int = my_stoi(record);
    TKO result = def;
    result.key.buttonData.key = static_cast<KeyCode>(key_int);

    return result;
}

template<>
void rconfig::set(std::string name, TKO value)
{
    uint32_t name_hash = HASH_RUNTIME(name.c_str());

    // Access the key as int and convert to string
    int key_int = static_cast<int>(value.key.buttonData.key);
    this->set_record(name_hash, std::to_string(key_int));
}
