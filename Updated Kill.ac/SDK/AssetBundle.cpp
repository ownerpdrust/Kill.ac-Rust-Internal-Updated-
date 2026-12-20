#include "pch.h"

AssetBundle* AssetBundle::LoadFromMemory(unsigned char* Buffer, int arraySize)
{
	using Load = uint64_t(__fastcall*)(ManagedSpanWrapper*, unsigned int);
	static const auto load = reinterpret_cast<Load>(detail::resolve_icall(_("UnityEngine.AssetBundle::LoadFromMemory_Internal_Injected")));
	if (!Buffer || arraySize < 1 || !load)
		return nullptr;

	ManagedSpanWrapper span{};
	span.begin = Buffer;
	span.length = arraySize;

	uint64_t slot = load(&span, 0);
	if (slot & 1)
	{
		using Target = uint64_t(__fastcall*)(uint64_t);
		static const auto target = reinterpret_cast<Target>(Memory::GetExport((ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_gchandle_get_target")));
		slot = target ? target(static_cast<uint32_t>(slot)) : 0;
	}
	return slot ? reinterpret_cast<AssetBundle*>(Memory::read<uint64_t>(slot)) : nullptr;
}

AssetBundle* AssetBundle::LoadFromFile(UnityString* path, unsigned int crc, unsigned int offset)
{
	ILCall(AssetBundle*, AssetBundle * (*)(UnityString*), "AssetBundle", "LoadFromFile", 1, "UnityEngine", path);

	//static const auto ActiveSelf = *reinterpret_cast<AssetBundle * (**)(string_t*)>(il2cpp::search::FindMethod(_("AssetBundle"), _("LoadFromFile"), 1, _(""), _("UnityEngine")));
	//if (!Memory::IsValidCheck(ActiveSelf))
	//	return {};

	//static auto func_info = il2cpp::detail::g_uwd_caller->generate(ActiveSelf);
	//// AssetBundle* out;
	//return il2cpp::detail::g_uwd_caller->call<AssetBundle*>(&func_info, path);
}

static const unsigned char base64_table[256] = {
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,62,64,64,64,63,52,53,54,55,56,57,58,59,60,61,64,64,64,0,64,64,
	64,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,64,64,64,64,64,
	64,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64
};

bool base64_decode(const char* input, size_t in_len, std::vector<uint8_t>& out) {
	if (!input || in_len == 0)
		return false;

	out.clear();
	out.reserve(in_len * 3 / 4);

	uint32_t buffer = 0;
	int bits_collected = 0;

	for (size_t i = 0; i < in_len; ++i) {
		unsigned char c = input[i];
		if (c == '=')
			break;

		unsigned char value = base64_table[c];
		if (value == 64)
			continue; // ignore invalid characters

		buffer = (buffer << 6) | value;
		bits_collected += 6;

		if (bits_collected >= 8) {
			bits_collected -= 8;
			out.push_back(static_cast<uint8_t>((buffer >> bits_collected) & 0xFF));
		}
	}

	return true;
}
bool Base64::IsBase64(uint8_t c)
{
	return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || (c == '+') || (c == '/'));
}

void Base64::Decode(const char* encodedStr, int in_len, std::vector<uint8_t>& out)
{
	static const std::string base64_chars = _("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/");

	int  i = 0;
	int  j = 0;
	int  in_ = 0;
	uint8_t char_array_4[4], char_array_3[3];

	while (in_len-- && (encodedStr[in_] != '=') && Base64::IsBase64(encodedStr[in_]))
	{
		char_array_4[i++] = encodedStr[in_];
		in_++;
		if (i == 4)
		{
			for (i = 0; i < 4; i++)
				char_array_4[i] = base64_chars.find(char_array_4[i]);

			char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
			char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
			char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

			for (i = 0; (i < 3); i++)
				out.push_back(char_array_3[i]);
			i = 0;
		}
	}

	if (i)
	{
		for (j = i; j < 4; j++)
			char_array_4[j] = 0;

		for (j = 0; j < 4; j++)
			char_array_4[j] = base64_chars.find(char_array_4[j]);

		char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
		char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
		char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

		for (j = 0; (j < i - 1); j++)
			out.push_back(char_array_3[j]);
	}

	out.push_back(0);
	out.push_back(0);
}

std::string Base64::Encode(const std::vector<uint8_t>& data)
{
	static constexpr char sEncodingTable[] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
											  'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
											  'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
											  'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
											  '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/' };

	size_t      in_len = data.size();
	size_t      out_len = 4 * ((in_len + 2) / 3);
	std::string ret(out_len, '\0');
	size_t      i;
	char* p = const_cast<char*>(ret.c_str());

	for (i = 0; i < in_len - 2; i += 3)
	{
		*p++ = sEncodingTable[(data[i] >> 2) & 0x3F];
		*p++ = sEncodingTable[((data[i] & 0x3) << 4) | ((int)(data[i + 1] & 0xF0) >> 4)];
		*p++ = sEncodingTable[((data[i + 1] & 0xF) << 2) | ((int)(data[i + 2] & 0xC0) >> 6)];
		*p++ = sEncodingTable[data[i + 2] & 0x3F];
	}
	if (i < in_len)
	{
		*p++ = sEncodingTable[(data[i] >> 2) & 0x3F];
		if (i == (in_len - 1))
		{
			*p++ = sEncodingTable[((data[i] & 0x3) << 4)];
			*p++ = '=';
		}
		else
		{
			*p++ = sEncodingTable[((data[i] & 0x3) << 4) | ((int)(data[i + 1] & 0xF0) >> 4)];
			*p++ = sEncodingTable[((data[i + 1] & 0xF) << 2)];
		}
		*p++ = '=';
	}

	return ret;
}

AssetDownloader::AssetDownloader()
{
	auto crtbaseModule = LI_MODULE("steam_api64.dll");

	m_pSteamClient = LI_FN(SteamClient).in_safe(crtbaseModule.get())();
	pHSteamUser = LI_FN(SteamAPI_GetHSteamUser).in_safe(crtbaseModule.get())();
	pHSteamPipe = LI_FN(SteamAPI_GetHSteamPipe).in_safe(crtbaseModule.get())();
	m_pSteamHTTP = m_pSteamClient->GetISteamHTTP(pHSteamUser, pHSteamPipe, _("STEAMHTTP_INTERFACE_VERSION003"));
	steamUtils = m_pSteamClient->GetISteamUtils(pHSteamPipe, _(STEAMUTILS_INTERFACE_VERSION));
}

AssetDownloader::~AssetDownloader()
{
	auto crtbaseModule = LI_MODULE("steam_api64.dll");

	// Null checks are optional if you're sure they're always valid
	m_pSteamHTTP = nullptr;
	steamUtils = nullptr;

	// Optionally call SteamAPI_Shutdown if your app initialized the SteamAPI
	// (only do this if your code is responsible for SteamAPI_Init)
	LI_FN(SteamAPI_Shutdown).in_safe(crtbaseModule.get())();
}


bool myIsAlnum(char c) {
	// Check if c is a digit
	if (c >= '0' && c <= '9') return true;
	// Check if c is an uppercase letter
	if (c >= 'A' && c <= 'Z') return true;
	// Check if c is a lowercase letter
	if (c >= 'a' && c <= 'z') return true;
	return false;
}
static const std::string base64_chars4 =
"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
"abcdefghijklmnopqrstuvwxyz"
"0123456789+/";

inline bool is_base644(unsigned char c) {
	return (myIsAlnum(c) || (c == '+') || (c == '/'));
}

std::string base64_decode_string(const std::string& encoded) {
	size_t in_len = encoded.size();
	size_t i = 0;
	size_t j = 0;
	int in_ = 0;
	unsigned char char_array_4[4], char_array_3[3];
	std::string ret;

	while (in_len-- && (encoded[in_] != '=') && is_base644(encoded[in_])) {
		char_array_4[i++] = encoded[in_]; in_++;
		if (i == 4) {
			for (i = 0; i < 4; i++)
				char_array_4[i] = static_cast<unsigned char>(base64_chars4.find(char_array_4[i]));

			char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
			char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
			char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

			for (i = 0; i < 3; i++)
				ret += char_array_3[i];
			i = 0;
		}
	}

	if (i) {
		for (j = i; j < 4; j++)
			char_array_4[j] = 0;

		for (j = 0; j < 4; j++)
			char_array_4[j] = static_cast<unsigned char>(base64_chars4.find(char_array_4[j]));

		char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
		char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
		char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

		for (j = 0; j < i - 1; j++) ret += char_array_3[j];
	}

	return ret;
}
void AssetDownloader::SendRequest3(
	std::vector<uint8_t>& outJson,
	int seed,
	int size
) {
	static HTTPRequestHandle m_pRequest = 0;
	static SteamAPICall_t    m_pCallHandle = 0;
	static bool              m_bResult = false;
	char                     buff[192]{};

	std::string tmp;

	if (!m_pRequest || !m_bResult) {
		/*sprintf_s(buff, _("https://rustware.store/map_esp/index.php?seed=%llu&size=%llu"),
			seed, size);

		m_pRequest = m_pSteamHTTP->CreateHTTPRequest(k_EHTTPMethodGET, buff);

		m_pSteamHTTP->SetHTTPRequestHeaderValue(
			m_pRequest, _("CF-Access-Client-Secret"),
			_("fbf068466f71fb92f7c35ffddfd4d2e340ab6c96bdf22dd2bcc699ebee4ea604"));

		m_pSteamHTTP->SetHTTPRequestHeaderValue(
			m_pRequest, _("CF-Access-Client-Id"),
			_("fe9fecbdf3fa37590efc008866996824.access"));
			*/
		m_bResult = m_pSteamHTTP->SendHTTPRequest(m_pRequest, &m_pCallHandle);
	}

	if (!m_bResult) {
		outJson.clear();
		return;
	}

	uint32 bodySize = 0;

	// Loop until body is available
	while (bodySize == 0) {
		m_pSteamHTTP->GetHTTPResponseBodySize(m_pRequest, &bodySize);
	}

	tmp.resize(bodySize + 1);
	m_pSteamHTTP->GetHTTPResponseBodyData(m_pRequest, (unsigned char*)tmp.data(), bodySize);
	m_pSteamHTTP->ReleaseHTTPRequest(m_pRequest);

	//outJson = base64_decode_string(tmp.c_str());
	base64_decode(tmp.c_str(), tmp.length(), outJson);

	tmp.clear();
	m_pRequest = 0;
	m_pCallHandle = 0;
	m_bResult = false;
}
static const int B64index[256] = {
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,62,0,0,0,63,52,53,54,55,56,57,58,59,60,61,0,0,0,64,0,0,
	0,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,0,0,0,0,0,
	0,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51
};
std::vector<unsigned char> base64_decode(const std::string& input) {
	std::vector<unsigned char> out;
	out.reserve(input.size() * 3 / 4);

	int val = 0, valb = -8;
	for (unsigned char c : input) {
		if (B64index[c] == 0 && c != 'A') continue; // skip invalid chars/newlines
		val = (val << 6) + B64index[c];
		valb += 6;
		if (valb >= 0) {
			out.push_back((val >> valb) & 0xFF);
			valb -= 8;
		}
	}
	return out;
}

std::unordered_map<uint64_t, std::vector<uint8_t>> fontCache;

void AssetBundle::Unload(bool all)
{
	ILCall(void, void(*)(AssetBundle*, bool), "AssetBundle", "Unload", 1, "UnityEngine", this, all);
}

Shader* AssetBundle::LoadAsset(UnityString* str, const char* klass, const char* namespacez)
{
	static uintptr_t shaderClassTypeObject = 0x402402;

	if (shaderClassTypeObject == 0x402402)
	{
		auto shaderClass = il2cpp::FindClass(klass, namespacez);
		auto shaderClassType = detail::class_get_type(shaderClass);
		shaderClassTypeObject = detail::type_get_object(shaderClassType);
	}

	ILCall(Shader*, Shader * (*)(AssetBundle*, UnityString*, uintptr_t), "AssetBundle", "LoadAsset_Internal", 2, "UnityEngine", this, str, shaderClassTypeObject);
}

void AssetDownloader::ClearAllCachedMemory()
{
	espfont.clear();
	icoin.clear();
	icons2.clear();
	verdana_font.clear();
	aether_icon_b.clear();
	aether_icon_a.clear();
	pixel_font2.clear();
}

static il2cppArray<UnityString*>* BundleGetAllAssetNames(AssetBundle* bundle)
{
	ILCall(il2cppArray<UnityString*>*, il2cppArray<UnityString*>*(*)(AssetBundle*),
		"AssetBundle", "GetAllAssetNames", 0, "UnityEngine", bundle);
}

namespace {
	// Per-bundle catalog cache. Populated on first ResolveBundleAssetName call.
	// Names stored lowercase so lookups can be case-insensitive without
	// allocating per-comparison.
	static std::unordered_map<AssetBundle*, std::vector<std::string>> g_bundleCatalogs;

	static void ToLowerInplace(std::string& s)
	{
		for (auto& c : s) {
			if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
		}
	}

	static bool EnsureCatalog(AssetBundle* bundle)
	{
		auto it = g_bundleCatalogs.find(bundle);
		if (it != g_bundleCatalogs.end())
			return !it->second.empty();

		auto& cat = g_bundleCatalogs[bundle];
		auto names = BundleGetAllAssetNames(bundle);
		if (!Memory::IsValidCheck(names))
			return false;

		cat.reserve((size_t)names->m_uMaxLength);
		for (uint32_t i = 0; i < (uint32_t)names->m_uMaxLength; i++) {
			UnityString* s = ((UnityString**)names->GetData())[i];
			if (!Memory::IsValidCheck(s)) continue;
			std::string n = s->read_string();
			ToLowerInplace(n);
			cat.push_back(std::move(n));
		}
		return !cat.empty();
	}
}

std::string ResolveBundleAssetName(AssetBundle* bundle, const char* requested)
{
	if (!Memory::IsValidCheck(bundle) || !requested || !*requested)
		return std::string();
	if (!EnsureCatalog(bundle))
		return std::string();

	const auto& cat = g_bundleCatalogs[bundle];

	std::string req = requested;
	ToLowerInplace(req);
	for (auto& c : req) if (c == '\\') c = '/';

	for (const auto& n : cat)
		if (n == req)
			return n;

	// Suffix match at a path boundary: lets callers pass a bare filename
	// or partial path (e.g. "guish.shader" -> "assets/.../guish.shader").
	for (const auto& n : cat) {
		if (n.size() < req.size()) continue;
		size_t pos = n.size() - req.size();
		if (n.compare(pos, req.size(), req) != 0) continue;
		if (pos == 0 || n[pos - 1] == '/')
			return n;
	}

	return std::string();
}


template <class T>
T AssetBundle::LoadAsset(const char* name, const char* ns, const char* klass)
{
	std::string resolved = ResolveBundleAssetName(this, name);
	if (resolved.empty())
		return T();

	using LocalP = T(*)(AssetBundle*, UnityString*, uintptr_t);
	ILCall(T, LocalP, "AssetBundle", "LoadAsset_Internal", 2, "UnityEngine", this, UnityString::New(resolved.c_str()), il2cpp::FindTypeObject(klass, ns));
}

template Shader* AssetBundle::LoadAsset<Shader*>(const char*, const char*, const char*);
template GameObject* AssetBundle::LoadAsset<GameObject*>(const char*, const char*, const char*);
template RenderTexture* AssetBundle::LoadAsset<RenderTexture*>(const char*, const char*, const char*);
