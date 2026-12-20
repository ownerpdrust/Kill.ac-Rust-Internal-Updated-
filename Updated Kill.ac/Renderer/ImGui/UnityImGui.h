#pragma once
#include "../../Il2Cpp/Unity6Resolve.h"

// why the menu gave up, on the console, once per place (as Novacaine)
inline bool MenuFail(const char* where, int line, const char* why)
{
	static int reported[32]{};
	for (int& seen : reported)
	{
		if (seen == line)
			return false;
		if (!seen)
		{
			seen = line;
			break;
		}
	}
	ConsolePrint("menu failed: %s line %d: %s\n", where, line, why);
	return false;
}






inline uintptr_t* FromClass(const char* name, const char* namespaze)
{
	auto klass = il2cpp::FindClass(name, namespaze);

	if (!klass)
		return nullptr;

	auto type = detail::class_get_type(klass);

	if (!type)
		return nullptr;

	return (uintptr_t*)detail::type_get_object(type);
}

#define IL2CPP_ZERO_LEN_ARRAY 0


template <typename T> struct WeakArray
{
	uint64_t lenght;
	union {
		T         data[IL2CPP_ZERO_LEN_ARRAY];
		uintptr_t ptr;
	};
};

static ImVec2 ScreenToImgui2(Vector2 point)
{
	return { point.x, Screen::GetHeight() - point.y };
}

class UnsafeUtility {
public:
	//Unity.Collections.LowLevel.Unsafe
	static void* PinGCObjectAndGetAddress(void* object, uintptr_t* gcHandle);
};


class Texture : public Object
{
public:
	int GetWidth();
	int GetHeight();
	void SetWidth(int width);
	void SetHeight(int height);

	bool set_filterMode(int mode);
};


class Shader
{
public:
	enum ShaderPropertyType // TypeDefIndex: 16988
	{
		// Fields
		Color = 0,
		Vector = 1,
		Float = 2,
		Range = 3,
		Texture = 4,
		Int = 5,
	};

	static Shader* Find(UnityString* name);

	static int PropertyToID(UnityString* name);

	int GetPropertyCount();
	UnityString* GetPropertyName(int index);
	int GetPropertyType(int propertyIndex);
	bool HasProperty(UnityString* str);
};

class Material : public Object {
public:
	void ctor(Shader* shader);
	static Material* New();
	void SetFloat(UnityString* name, float value);
	Shader* get_Shader();
	void set_Shader(Shader* shader);
	void SetColor(UnityString* name, CColor clr);
	void SetInt(UnityString* name, int lol);
	Texture* GetTexture(UnityString* name);
};


class Renderer_ {
public:
	Material* get_material();
	void set_material(Material* mat);
	Material* get_sharedMaterial();
	void set_sharedMaterial(Material* mat);
	void set_reflectionProbeUsage(int type);
};

class Texture2D : public Texture
{
public:
	void ctor(int a1, int a2, int a3, bool a4, bool a5);
	bool ctorUnity6(int width, int height, int textureFormat, bool mipChain, bool linear);
	bool LoadRawTextureDataUnity6(const void* data, int size);
	bool ApplyUnity6(bool updateMipmaps, bool makeNoLongerReadable);
	static Texture2D* New2(int width, int height);
	Texture2D* New();
	void ctor2(int a1, int a2);
	void SetPixels(Array<CColor>* clr);
	Array<CColor>* GetPixels();
	bool Resize(int width, int height)
	{
		ILCall(bool, bool(*)(void*, int, int), "Texture2D", "Resize", 2, "UnityEngine", this, width, height);
	}

	void Apply()
	{
		ILCall(void, void(*)(void*), "Texture2D", "Apply", -1, "UnityEngine", this);
	}

	void Apply(bool a1, bool a2)
	{
		ILCall(void, void(*)(void*, bool, bool), "Texture2D", "Apply", 2, "UnityEngine", this, a1, a2);
	}

	uint8_t* GetWritableImageData(int32_t a1)
	{
		ILCall(uint8_t*, uint8_t * (*)(void*, int32_t), "Texture2D", "GetWritableImageData", 1, "UnityEngine", this, a1);
	}

	unsigned long GetRawImageDataSize()
	{
		ILCall(unsigned long, unsigned long(*)(void*), "Texture2D", "GetImageDataSize", 0, "UnityEngine", this);
	}

	WeakArray<uint8_t> GetRawTextureData_byte()
	{
		auto arrayLen = GetRawImageDataSize();

		auto writableData = GetWritableImageData(0);

		WeakArray<uint8_t> arr;
		arr.lenght = arrayLen;
		arr.ptr = (uintptr_t)writableData;

		return arr;
		//((CArray<uint8_t> * (__thiscall*)(void*))(addr))(this);
	}
};

class MaterialPropertyBlock
{
public:
	void ctor();
	void SetTexture(uint32_t a1, Texture* tex);


	static MaterialPropertyBlock* New();
};

class Mesh {
public:
	void ctor();
	void MarkDynamic();
	void Clear(bool va);
	void set_subMeshCount(int aa);
	void UploadMeshData(bool aa);
	static Mesh* New()
	{
		auto klass = il2cpp::FindClass(_("Mesh"), _("UnityEngine"));
		return (Mesh*)detail::object_new(klass);
	}
};


class CommandBuffer {
public:
	void ctor();
	void Clear();


	static CommandBuffer* New();


	void SetViewport(Rect* a1);
	void SetViewProjectionMatrices(Matrix4x4* a1, Matrix4x4* a2);
	void SetName(UnityString* name);
	void EnableScissorRect(Rect* rect);
	void DisableScissorRect();
	void DrawMesh(Mesh* a1, Matrix4x4* a2, Material* a3, uint32_t a4, int32_t a5, MaterialPropertyBlock* a6);
};

struct RenderTexture
{
	static void ReleaseTemporary(RenderTexture* rt);
	static void SetActive(RenderTexture* rt);
	void Release();
	bool Create();
	void SetWidth(int width);
	void SetHeight(int height);
};

class RectTransform : public Transform {
public:
	void SetSizeDelta(Vector2 size);
	Rect GetRect();
};



static std::vector<VertexAttributeDescriptor> _vertexAttributes{};
static Material* _material = nullptr;
static Mesh* _mesh = nullptr;
static Shader* _shader = nullptr;
static Camera* _camera = nullptr;
static uint32_t                _textureID = 0;
static MaterialPropertyBlock* _materialProperties = nullptr;
static int                     _prevSubMeshCount = 1;

inline CommandBuffer* _commandBuffer;
inline ImFont* defaultFont;
inline ImFont* categoryFont;
inline ImFont* defaultFont2;
inline ImFont* menuTitleFont;

inline ImFont* icons12;
inline ImFont* icons14;

static Texture2D* _atlasTexture = nullptr;
inline uintptr_t _atlasTextureGcHandle = 0;

static Rect prevRect = {};
static RectTransform* _rectTransform = nullptr;
static Camera* _cameraUI = nullptr;
static Object* _uiRoot = nullptr;

static RenderTexture* _renderTexture = nullptr;

namespace TextureManager
{
	inline bool Initialize(ImGuiIO const& io)
	{
		auto atlasPtr = io.Fonts;
		if (!atlasPtr)
		{
			;
			return MenuFail("FontAtlas", __LINE__, "!atlasPtr");
		}

		unsigned char* out_pixels = nullptr;
		int            out_width = 0;
		int            out_height = 0;
		int            out_bytes_per_pixel = 0;

		;
		atlasPtr->GetTexDataAsRGBA32(&out_pixels, &out_width, &out_height, &out_bytes_per_pixel);
		;

		if (!out_pixels || out_width <= 0 || out_height <= 0 || out_bytes_per_pixel != 4)
		{
			;
			return MenuFail("FontAtlas", __LINE__, "!out_pixels || out_width <= 0 || out_height <= 0 || out_bytes_per_pixel != 4");
		}

		const size_t stride = static_cast<size_t>(out_width) * static_cast<size_t>(out_bytes_per_pixel);
		const size_t dataSize = stride * static_cast<size_t>(out_height);
		if (!stride || dataSize / stride != static_cast<size_t>(out_height) || dataSize > INT_MAX)
		{
			;
			return MenuFail("FontAtlas", __LINE__, "!stride || dataSize / stride != static_cast<size_t>(out_height) || dataSize > INT_MAX");
		}

		auto textureKlass = il2cpp::FindClass(_("Texture2D"), _("UnityEngine"));
		_atlasTexture = (Texture2D*)detail::object_new(textureKlass);
		if (!Memory::IsValidCheck(_atlasTexture))
		{
			;
			return MenuFail("FontAtlas", __LINE__, "!Memory::IsValidCheck(_atlasTexture)");
		}

		// TextureFormat.RGBA32 = 4. Use the exact Unity 6000 constructor;
		// the old overload-name search can select a GraphicsFormat overload.
		;
		if (!_atlasTexture->ctorUnity6(out_width, out_height, 4, false, false))
			return MenuFail("FontAtlas", __LINE__, "!_atlasTexture->ctorUnity6(out_width, out_height, 4, false, false)");

		;
		_atlasTexture = (Texture2D*)UnsafeUtility::PinGCObjectAndGetAddress(_atlasTexture, &_atlasTextureGcHandle);
		if (!Memory::IsValidCheck(_atlasTexture))
		{
			;
			return MenuFail("FontAtlas", __LINE__, "!Memory::IsValidCheck(_atlasTexture)");
		}
		;

		;
		if (!_atlasTexture->set_filterMode(0))
		{
			;
			return MenuFail("FontAtlas", __LINE__, "!_atlasTexture->set_filterMode(0)");
		}
		;

		;
		std::vector<uint8_t> flipped(dataSize);
		;
		for (int y = 0; y < out_height; ++y)
		{
			const size_t sourceIndex = static_cast<size_t>(y) * stride;
			const size_t destinationIndex = static_cast<size_t>(out_height - y - 1) * stride;
			memcpy(flipped.data() + destinationIndex, out_pixels + sourceIndex, stride);
		}

		;
		if (!_atlasTexture->LoadRawTextureDataUnity6(flipped.data(), static_cast<int>(dataSize)))
			return MenuFail("FontAtlas", __LINE__, "!_atlasTexture->LoadRawTextureDataUnity6(flipped.data(), static_cast<int>(dataSize))");

		if (!_atlasTexture->ApplyUnity6(false, false))
			return MenuFail("FontAtlas", __LINE__, "!_atlasTexture->ApplyUnity6(false, false)");

		io.Fonts->SetTexID((ImTextureID)(_atlasTexture));
		;
		return true;
	}

	inline void BuildFontAtlas(ImGuiIO const& io)
	{
		io.Fonts->AddFontDefault();
		io.Fonts->Flags = ImFontAtlasFlags_NoMouseCursors;
		io.Fonts->Build();
	}

} // namespace TextureManager

inline std::vector<uint8_t> tahoma{};
inline ImFont* font;
inline ImFont* fontb;
inline ImFont* icons;
namespace fonts
{
	inline ImFont* espTahoma;
	inline ImFont* espVerdana;
	inline ImFont* weaponIconFont;
	inline ImFont* logo;
	inline ImFont* esp;
	inline ImFont* defaultFont;
	inline ImFont* boldFont;
	inline ImFont* categoryFont;
	inline ImFont* fonts[8] = { };
	inline ImFont* IconsFonts;
	inline ImFont* aetherIcon;
	inline ImFont* PixelFont2;
	inline float defaultFontSize{};
}

class UnityImGui {
public:
	static void SetupFonts();
	static bool InitImGuiUnity(Camera* camera);
	static void AdjustRenderSize(float width, float height);
	static void RenderCustomDrawData(ImDrawData* draw_data, Camera* mainCam);
	static void ImGui_NewFrame(ImGuiIO& io);
	static void Shutdown();
};

class Renderer {
public:
	static void draw_rect(const ImVec2& position, const ImVec2& size, const CColor& color, float rounding = 0.f);
	static void RenderTextOutline(ImVec2 pos, ImColor color, ImColor outlineColor, const char* text);
	static void draw_box(const ImVec2& position, const ImVec2& size, float thickness, const CColor& color, float rounding = 0.f);
	static void draw_box_border(const ImVec2& position, const ImVec2& size, float thickness, const CColor& color,
		const CColor& border = CColor::black(), float rounding = 0.f);
};
