#pragma once
inline std::vector<uint8_t> espfont{};
inline std::vector<uint8_t> icoin{};
inline std::vector<uint8_t> icons2{};
inline std::vector<uint8_t> verdana_font{};
inline std::vector<uint8_t> aether_icon_b{};
inline std::vector<uint8_t> aether_icon_a{};
inline std::vector<uint8_t> pixel_font2{};

inline ISteamClient* m_pSteamClient = nullptr;
inline HSteamUser    pHSteamUser = 0;
inline HSteamPipe    pHSteamPipe = 0;
inline ISteamHTTP* m_pSteamHTTP = nullptr;
inline ISteamUtils* steamUtils{};
inline HSteamUser SteamAPI_GetHSteamUser()
{
	return 0;
};

namespace Base64
{
	bool IsBase64(uint8_t c);
	void Decode(const char* encodedStr, int in_len, std::vector<uint8_t>& out);
	std::string Encode(const std::vector<uint8_t>& data);
} // namespace Base64

class AssetBundle;

// the asset's own entry in the bundle's list, so a bare file name or other case still loads
std::string ResolveBundleAssetName(AssetBundle* bundle, const char* requested);

class AssetDownloader {
public:
	AssetDownloader();
	~AssetDownloader();
public:
	void ClearAllCachedMemory();
	void SendRequest3(
		std::vector<uint8_t>& outJson,
		int seed, int size
	);
private:
	std::unordered_map<uint64_t, bool> loadedFonts;

	// Wrapper that handles caching internally

};
class Shader;

// Unity 6 icalls take a span by reference
struct ManagedSpanWrapper
{
	void* begin;
	int   length;
};

class AssetBundle {
public:
	AssetBundle* LoadFromMemory(unsigned char* Buffer, int arraySize);
	Shader* LoadAsset(UnityString* str, const char* klass, const char* namespacez);
	void Unload(bool all);
	template <class T>
	T LoadAsset(const char* name, const char* ns, const char* klass);

	template<typename T>
	T* LoadAsset_2(const char* name, void* type, bool dontDestroy = false)
	{
		// Resolve name against the bundle's catalog (handles "Assets/" vs
		// "assets/" and bare-filename calls). See ResolveBundleAssetName.
		std::string resolved = ResolveBundleAssetName(this, name);
		if (resolved.empty())
			return nullptr;

		using LocalP = T*(*)(AssetBundle*, UnityString*, void*);
		static uintptr_t method = 0x402402;
		if (method == 0x402402)
			method = il2cpp::FindMethod(_("AssetBundle"), _("LoadAsset_Internal"), 2, _(""), _("UnityEngine"));

		static auto addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(method));
		if (!Memory::IsValidCheck(addr))
			return nullptr;

		static auto func_info = detail::g_uwd_caller->generate(addr);
		T* asset = detail::g_uwd_caller->call<T*>(&func_info, this, UnityString::New(resolved.c_str()), type);

		if (!asset)
			return nullptr;

		reinterpret_cast<Object*>(asset)->Keep();

		if (dontDestroy) {
			auto inst = Object::Instantiate(reinterpret_cast<Object*>(asset));
			if (!inst)
				return asset;
			return reinterpret_cast<T*>(inst);
		}

		return asset;
	}
	AssetBundle* LoadFromFile(UnityString* path, unsigned int crc, unsigned int offset);
};