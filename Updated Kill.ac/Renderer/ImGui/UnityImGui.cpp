#include "pch.h"
#include "fonts.h"

namespace
{
	uintptr_t g_shaderGcHandle = 0;
	uintptr_t g_materialGcHandle = 0;
	uintptr_t g_meshGcHandle = 0;
	uintptr_t g_materialPropertiesGcHandle = 0;
	uintptr_t g_commandBufferGcHandle = 0;
	uintptr_t g_systemUiGcHandle = 0;
	uintptr_t g_attributeArrayGcHandle = 0;
	il2cppArray<VertexAttributeDescriptor>* g_attributeArray = nullptr;

	void FreeGcHandle(uintptr_t& handle)
	{
		using Fn = void (*)(uint32_t);
		static auto fn = reinterpret_cast<Fn>(Memory::GetExport(
			(ULONG64)Memory::ModuleBase(_("GameAssembly.dll")), _("il2cpp_gchandle_free")));
		if (fn && handle)
			fn(static_cast<uint32_t>(handle));
		handle = 0;
	}
}

namespace Unity6
{
	template <typename T>
	T Method(uintptr_t rva)
	{
		return m_game_assembly ? reinterpret_cast<T>(m_game_assembly + rva) : nullptr;
	}
}

void* UnsafeUtility::PinGCObjectAndGetAddress(void* object, uintptr_t* gcHandle)
{
	using NewGCHandle = uint32_t(*)(void*, bool);
	static auto newGCHandle = reinterpret_cast<NewGCHandle>(Memory::GetExport(
		(ULONG64)Memory::ModuleBase(_("GameAssembly.dll")),
		_("il2cpp_gchandle_new")));

	if (!Memory::IsValidCheck(newGCHandle) || !Memory::IsValidCheck(object))
		return {};

	const uint32_t handle = newGCHandle(object, true);
	if (!handle)
	{
		return {};
	}

	if (gcHandle)
		*gcHandle = (uintptr_t)handle;

	return object;
}

Shader* Shader::Find(UnityString* name)
{
	using Fn = Shader* (*)(UnityString*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Shader"), _("Find"), 1, _("UnityEngine"));
	return fn && name ? fn(name, nullptr) : nullptr;
}

int Shader::PropertyToID(UnityString* name)
{
	using Fn = int (*)(UnityString*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Shader"), _("PropertyToID"), 1, _("UnityEngine"));
	return fn && name ? fn(name, nullptr) : 0;
}

int Shader::GetPropertyType(int propertyIndex)
{
	using Fn = int (*)(Shader*, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Shader"), _("GetPropertyType"), 1, _("UnityEngine"));
	return fn && this ? fn(this, propertyIndex, nullptr) : 0;
}

UnityString* Shader::GetPropertyName(int index)
{
	using Fn = UnityString* (*)(Shader*, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Shader"), _("GetPropertyName"), 1, _("UnityEngine"));
	return fn && this ? fn(this, index, nullptr) : nullptr;
}

bool Shader::HasProperty(UnityString* str)
{
	using Fn = bool (*)(Shader*, UnityString*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Shader"), _("HasProperty"), 1, _("UnityEngine"));
	return fn && this && str ? fn(this, str, nullptr) : false;
}

int Shader::GetPropertyCount()
{
	using Fn = int (*)(Shader*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Shader"), _("GetPropertyCount"), 0, _("UnityEngine"));
	return fn && this ? fn(this, nullptr) : 0;
}

void Texture::SetWidth(int width)
{
	using Fn = void (*)(Texture*, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Texture"), _("set_width"), 1, _("UnityEngine"));
	if (fn && this) fn(this, width, nullptr);
}

void Texture::SetHeight(int height)
{
	using Fn = void (*)(Texture*, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Texture"), _("set_height"), 1, _("UnityEngine"));
	if (fn && this) fn(this, height, nullptr);
}


int Texture::GetWidth()
{
	using Fn = int (*)(Texture*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Texture"), _("get_width"), 0, _("UnityEngine"));
	return fn && this ? fn(this, nullptr) : 0;
}

int Texture::GetHeight()
{
	using Fn = int (*)(Texture*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Texture"), _("get_height"), 0, _("UnityEngine"));
	return fn && this ? fn(this, nullptr) : 0;
}

bool Texture::set_filterMode(int mode)
{
	using SetFilterMode = void(*)(Texture*, int, void*);
	static auto setter = Unity6::Resolve<SetFilterMode>(
		_("Texture"), _("set_filterMode"), 1, _("UnityEngine"));

	if (!Memory::IsValidCheck(setter) || !Memory::IsValidCheck(this))
		return false;

	setter(this, mode, nullptr);
	return true;
}

Material* Material::New()
{
	uintptr_t klass = il2cpp::FindClass(_("Material"), _("UnityEngine"));

	return (Material*)detail::object_new(klass);
}


void Material::ctor(Shader* shader)
{
	using Fn = void (*)(Material*, Shader*, void*);
	static auto fn = Unity6::ResolveOverload<Fn>(
		_("Material"), _(".ctor"), 1, 0, _("shader"), _("UnityEngine"));
	if (fn && this && shader) fn(this, shader, nullptr);
}


Shader* Material::get_Shader()
{
	if (!Memory::IsValidCheck(this))
		return nullptr;

	using Fn = Shader* (*)(Material*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Material"), _("get_shader"), 0, _("UnityEngine"));
	return fn ? fn(this, nullptr) : nullptr;
}


Texture* Material::GetTexture(UnityString* name)
{
	if (!Memory::IsValidCheck(this))
		return nullptr;

	using Fn = Texture* (*)(Material*, int, void*);
	// Overloaded: GetTexture(string) vs GetTexture(int nameID). We want int.
	static auto fn = Unity6::ResolveOverload<Fn>(
		_("Material"), _("GetTexture"), 1, 0, _("nameID"),
		_("UnityEngine"));
	return fn && name ? fn(this, Shader::PropertyToID(name), nullptr) : nullptr;
}

void Material::SetInt(UnityString* name, int lol)
{
	if (!Memory::IsValidCheck(this))
		return;
	using Fn = void (*)(Material*, int, int, void*);
	// Overloaded: SetInt(string,int) vs SetInt(int nameID,int). We want int.
	static auto fn = Unity6::ResolveOverload<Fn>(
		_("Material"), _("SetInt"), 2, 0, _("nameID"),
		_("UnityEngine"));
	if (fn && name) fn(this, Shader::PropertyToID(name), lol, nullptr);
}
void Material::set_Shader(Shader* shader)
{
	if (!Memory::IsValidCheck(this))
		return;

	using Fn = void (*)(Material*, Shader*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Material"), _("set_shader"), 1, _("UnityEngine"));
	if (fn) fn(this, shader, nullptr);
}

void Renderer_::set_reflectionProbeUsage(int type)
{
	if (!Memory::IsValidCheck(this))
		return;

	using Fn = void (*)(Renderer_*, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Renderer"), _("set_reflectionProbeUsage"), 1, _("UnityEngine"));
	if (fn) fn(this, type, nullptr);
}

void Renderer_::set_material(Material* mat) {

	if (!Memory::IsValidCheck(this))
		return;

	using Fn = void (*)(Renderer_*, Material*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Renderer"), _("set_material"), 1, _("UnityEngine"));
	if (fn) fn(this, mat, nullptr);
}

Material* Renderer_::get_material()
{
    if (!Memory::IsValidCheck(this)) return nullptr;
    ILCall(Material*, Material*(*)(void*), "Renderer", "GetMaterial", 0, "UnityEngine", this);
}

Material* Renderer_::get_sharedMaterial() {

	if (!Memory::IsValidCheck(this))
		return nullptr;

	using Fn = Material* (*)(Renderer_*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Renderer"), _("get_sharedMaterial"), 0, _("UnityEngine"));
	return fn ? fn(this, nullptr) : nullptr;
}

void Renderer_::set_sharedMaterial(Material* mat) {

	if (!Memory::IsValidCheck(this) || !Memory::IsValidCheck(mat))
		return;

	using Fn = void (*)(Renderer_*, Material*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Renderer"), _("set_sharedMaterial"), 1, _("UnityEngine"));
	if (fn) fn(this, mat, nullptr);
}


void Material::SetColor(UnityString* name, CColor clr)
{
	if (!Memory::IsValidCheck(this))
		return;

	using Fn = void (*)(Material*, int, CColor, void*);
	// Overloaded: SetColor(string,Color) vs SetColor(int nameID,Color). We want int.
	static auto fn = Unity6::ResolveOverload<Fn>(
		_("Material"), _("SetColor"), 2, 0, _("nameID"),
		_("UnityEngine"));
	if (fn && name) fn(this, Shader::PropertyToID(name), clr, nullptr);
}

void Texture2D::ctor(int a1, int a2, int a3, bool a4, bool a5)
{
	ctorUnity6(a1, a2, a3, a4, a5);
}

bool Texture2D::ctorUnity6(int width, int height, int textureFormat, bool mipChain, bool linear)
{
	using Constructor = void(*)(Texture2D*, int, int, int, bool, bool, void*);
	static auto constructor = Unity6::ResolveOverload<Constructor>(
		_("Texture2D"), _(".ctor"), 5, 3, _("mipChain"),
		_("UnityEngine"));

	if (!Memory::IsValidCheck(constructor))
		return false;

	constructor(this, width, height, textureFormat, mipChain, linear, nullptr);
	return true;
}

bool Texture2D::LoadRawTextureDataUnity6(const void* data, int size)
{
	using LoadRawTextureData = void(*)(Texture2D*, const void*, int, void*);
	static auto loader = Unity6::Resolve<LoadRawTextureData>(
		_("Texture2D"), _("LoadRawTextureData"), 2, _("UnityEngine"));

	if (!Memory::IsValidCheck(loader) || !data || size <= 0)
		return false;

	loader(this, data, size, nullptr);
	return true;
}

bool Texture2D::ApplyUnity6(bool updateMipmaps, bool makeNoLongerReadable)
{
	using ApplyTexture = void(*)(Texture2D*, bool, bool, void*);
	static auto apply = Unity6::Resolve<ApplyTexture>(
		_("Texture2D"), _("Apply"), 2, _("UnityEngine"));

	if (!Memory::IsValidCheck(apply))
		return false;

	apply(this, updateMipmaps, makeNoLongerReadable, nullptr);
	return true;
}

void Texture2D::SetPixels(Array<CColor>* clr)
{
	using Fn = void (*)(Texture2D*, Array<CColor>*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Texture2D"), _("SetPixels"), 1, _("UnityEngine"));
	if (fn && this && clr) fn(this, clr, nullptr);
}

Array<CColor>* Texture2D::GetPixels()
{
	using Fn = Array<CColor>* (*)(Texture2D*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Texture2D"), _("GetPixels"), 0, _("UnityEngine"));
	return fn && this ? fn(this, nullptr) : nullptr;
}

void Texture2D::ctor2(int a1, int a2)
{
	using Fn = void (*)(Texture2D*, int, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Texture2D"), _(".ctor"), 2, _("UnityEngine"));
	if (fn && this) fn(this, a1, a2, nullptr);
}

Texture2D* Texture2D::New2(int width, int height)
{
	uintptr_t Texture2DClass = 0;
	if (!Texture2DClass)
	{
		Texture2DClass = (uintptr_t)il2cpp::FindClass(_("Texture2D"), _("UnityEngine"));
	}
	Texture2D* texture2D = reinterpret_cast<Texture2D*>(detail::object_new(Texture2DClass));

	texture2D->ctor2(width, height);
	return texture2D;
}

Texture2D* Texture2D::New()
{
	uintptr_t klass = il2cpp::FindClass(_("Texture2D"), _("UnityEngine"));

	return (Texture2D*)detail::object_new(klass);
}


void MaterialPropertyBlock::ctor()
{
	using Fn = void (*)(MaterialPropertyBlock*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("MaterialPropertyBlock"), _(".ctor"), 0, _("UnityEngine"));
	if (fn && this) fn(this, nullptr);
}

MaterialPropertyBlock* MaterialPropertyBlock::New()
{
	auto klass = il2cpp::FindClass(_("MaterialPropertyBlock"), _("UnityEngine"));

	return (MaterialPropertyBlock*)detail::object_new(klass);
}

CommandBuffer* CommandBuffer::New()
{
	auto klass = il2cpp::FindClass(_("CommandBuffer"), _("UnityEngine.Rendering"));

	return (CommandBuffer*)detail::object_new(klass);
}

void MaterialPropertyBlock::SetTexture(uint32_t a1, Texture* tex)
{
	using Fn = void (*)(MaterialPropertyBlock*, int, Texture*, void*);
	// Two 2-arg SetTexture overloads: (string name, Texture) and
	// (int nameID, Texture). Disambiguate by 1st param name 'nameID'.
	static auto fn = Unity6::ResolveOverload<Fn>(
		_("MaterialPropertyBlock"), _("SetTexture"), 2, 0, _("nameID"),
		_("UnityEngine"));
	if (fn && this) fn(this, static_cast<int>(a1), tex, nullptr);
}

void CommandBuffer::Clear()
{
	using Fn = void (*)(CommandBuffer*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("CommandBuffer"), _("Clear"), 0, _("UnityEngine.Rendering"));
	if (fn && this) fn(this, nullptr);
}

void CommandBuffer::ctor()
{
	using Fn = void (*)(CommandBuffer*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("CommandBuffer"), _(".ctor"), 0, _("UnityEngine.Rendering"));
	if (fn && this) fn(this, nullptr);
}

void CommandBuffer::SetName(UnityString* name)
{
	using Fn = void (*)(CommandBuffer*, UnityString*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("CommandBuffer"), _("set_name"), 1, _("UnityEngine.Rendering"));
	if (fn && this && name) fn(this, name, nullptr);
}


void CommandBuffer::SetViewport(Rect* a1)
{
	using Fn = void (*)(CommandBuffer*, Rect, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("CommandBuffer"), _("SetViewport"), 1, _("UnityEngine.Rendering"));
	if (fn && this && a1) fn(this, *a1, nullptr);
}

void CommandBuffer::SetViewProjectionMatrices(Matrix4x4* a1, Matrix4x4* a2)
{
	using Fn = void (*)(CommandBuffer*, Matrix4x4, Matrix4x4, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("CommandBuffer"), _("SetViewProjectionMatrices"), 2, _("UnityEngine.Rendering"));
	if (fn && this && a1 && a2) fn(this, *a1, *a2, nullptr);
}

void CommandBuffer::EnableScissorRect(Rect* rect)
{
	using Fn = void (*)(CommandBuffer*, Rect, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("CommandBuffer"), _("EnableScissorRect"), 1, _("UnityEngine.Rendering"));
	if (fn && this && rect) fn(this, *rect, nullptr);
}

void CommandBuffer::DisableScissorRect()
{
	using Fn = void (*)(CommandBuffer*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("CommandBuffer"), _("DisableScissorRect"), 0, _("UnityEngine.Rendering"));
	if (fn && this) fn(this, nullptr);
}

void CommandBuffer::DrawMesh(
	Mesh* mesh,
	Matrix4x4* matrix,
	Material* material,
	uint32_t submesh,
	int32_t shaderPass,
	MaterialPropertyBlock* properties)
{
	using Fn = void (*)(CommandBuffer*, Mesh*, Matrix4x4, Material*, int, int, MaterialPropertyBlock*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("CommandBuffer"), _("DrawMesh"), 6, _("UnityEngine.Rendering"));
	if (fn && this && mesh && matrix && material)
		fn(this, mesh, *matrix, material, static_cast<int>(submesh), shaderPass, properties, nullptr);
}


void Mesh::ctor()
{
	using Fn = void (*)(Mesh*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Mesh"), _(".ctor"), 0, _("UnityEngine"));
	if (fn && this) fn(this, nullptr);
}

void Mesh::MarkDynamic()
{
	using Fn = void (*)(Mesh*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Mesh"), _("MarkDynamic"), 0, _("UnityEngine"));
	if (fn && this) fn(this, nullptr);
}

void Mesh::Clear(bool va)
{
	using Fn = void (*)(Mesh*, bool, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Mesh"), _("Clear"), 1, _("UnityEngine"));
	if (fn && this) fn(this, va, nullptr);
}

void Mesh::set_subMeshCount(int aa)
{
	using Fn = void (*)(Mesh*, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Mesh"), _("set_subMeshCount"), 1, _("UnityEngine"));
	if (fn && this) fn(this, aa, nullptr);
}

void Mesh::UploadMeshData(bool aa)
{
	using Fn = void (*)(Mesh*, bool, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Mesh"), _("UploadMeshData"), 1, _("UnityEngine"));
	if (fn && this) fn(this, aa, nullptr);
}

void RenderTexture::ReleaseTemporary(RenderTexture* rt)
{
	using Fn = void (*)(RenderTexture*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("RenderTexture"), _("ReleaseTemporary"), 1, _("UnityEngine"));
	if (fn && rt) fn(rt, nullptr);
}

void RenderTexture::SetActive(RenderTexture* rt)
{
	using Fn = void (*)(RenderTexture*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("RenderTexture"), _("set_active"), 1, _("UnityEngine"));
	if (fn) fn(rt, nullptr);
}

void RenderTexture::Release()
{
	using Fn = void (*)(RenderTexture*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("RenderTexture"), _("Release"), 0, _("UnityEngine"));
	if (fn && this) fn(this, nullptr);
}

bool RenderTexture::Create()
{
	using Fn = bool (*)(RenderTexture*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("RenderTexture"), _("Create"), 0, _("UnityEngine"));
	return fn && this ? fn(this, nullptr) : false;
}

void RenderTexture::SetWidth(int width)
{
	using Fn = void (*)(RenderTexture*, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("RenderTexture"), _("set_width"), 1, _("UnityEngine"));
	if (fn && this) fn(this, width, nullptr);
}

void RenderTexture::SetHeight(int height)
{
	using Fn = void (*)(RenderTexture*, int, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("RenderTexture"), _("set_height"), 1, _("UnityEngine"));
	if (fn && this) fn(this, height, nullptr);
}

void RectTransform::SetSizeDelta(Vector2 size)
{
	using Fn = void (*)(RectTransform*, Vector2, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("RectTransform"), _("set_sizeDelta"), 1, _("UnityEngine"));
	if (fn && this) fn(this, size, nullptr);
}

Rect RectTransform::GetRect()
{
	using Fn = Rect (*)(RectTransform*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("RectTransform"), _("get_rect"), 0, _("UnityEngine"));
	return fn && this ? fn(this, nullptr) : Rect{};
}


bool InitializeRenderResources()
{
	_shader = (Shader*)Core::MenuBundle->LoadAsset<Shader*>(_("guish.shader"), _("UnityEngine"), _("Shader")); // LoadAsset(_("DearImGui-Mesh"), shaderType);
	if (!Memory::IsValidCheck(_shader))
	{
		return MenuFail("InitializeRenderResources", __LINE__, "!Memory::IsValidCheck(_shader)");
	}

	_shader = (Shader*)UnsafeUtility::PinGCObjectAndGetAddress(_shader, &g_shaderGcHandle);
	if (!Memory::IsValidCheck(_shader))
	{
		return MenuFail("InitializeRenderResources", __LINE__, "!Memory::IsValidCheck(_shader)");
	}

	_material = Material::New();
	if (!Memory::IsValidCheck(_material))
	{
		return MenuFail("InitializeRenderResources", __LINE__, "!Memory::IsValidCheck(_material)");
	}
	_material->ctor(_shader);

	_material = (Material*)UnsafeUtility::PinGCObjectAndGetAddress(_material, &g_materialGcHandle);
	if (!Memory::IsValidCheck(_material))
	{
		return MenuFail("InitializeRenderResources", __LINE__, "!Memory::IsValidCheck(_material)");
	}

	//!! _material->setHideFlags(HideFlags::HideAndDontSave & ~HideFlags::DontUnloadUnusedAsset);
	_mesh = Mesh::New();
	if (!Memory::IsValidCheck(_mesh))
	{
		return MenuFail("InitializeRenderResources", __LINE__, "!Memory::IsValidCheck(_mesh)");
	}
	_mesh->ctor();

	_mesh = (Mesh*)UnsafeUtility::PinGCObjectAndGetAddress(_mesh, &g_meshGcHandle);
	if (!Memory::IsValidCheck(_mesh))
	{
		return MenuFail("InitializeRenderResources", __LINE__, "!Memory::IsValidCheck(_mesh)");
	}

	if (!TextureManager::Initialize(ImGui::GetIO()))
	{
		return MenuFail("InitializeRenderResources", __LINE__, "!TextureManager::Initialize(ImGui::GetIO())");
	}
	//TextureManager::BuildFontAtlas(ImGui::GetIO());
	return true;
}

void DontDestroyOnLoad(Object* object)
{
	using DontDestroyFunction = void(*)(Object*, void*);
	static auto dontDestroy = Unity6::Resolve<DontDestroyFunction>(
		_("Object"), _("DontDestroyOnLoad"), 1, _("UnityEngine"));

	if (!Memory::IsValidCheck(dontDestroy) || !Memory::IsValidCheck(object))
		return;

	dontDestroy(object, nullptr);
}

static void AddCommandBuffer(Camera* cam, int eventt, CommandBuffer* buffer)
{
	using Fn = void (*)(Camera*, int, CommandBuffer*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Camera"), _("AddCommandBuffer"), 2, _("UnityEngine"));
	if (fn && cam && buffer) fn(cam, eventt, buffer, nullptr);
}

static void RemoveCommandBuffer(Camera* cam, int eventt, CommandBuffer* buffer)
{
	using Fn = void (*)(Camera*, int, CommandBuffer*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Camera"), _("RemoveCommandBuffer"), 2, _("UnityEngine"));
	if (fn && cam && buffer) fn(cam, eventt, buffer, nullptr);
}

void UnityImGui::AdjustRenderSize(float width, float height)
{
	if (!Memory::IsValidCheck(_renderTexture) || !Memory::IsValidCheck(_rectTransform) || width <= 0.f || height <= 0.f)
		return;

	_renderTexture->Release();
	_renderTexture->SetWidth((int)width);
	_renderTexture->SetHeight((int)height);
	_renderTexture->Create();

	_rectTransform->SetSizeDelta(Vector2{ width, height });
}


// The prefab's canvas draws through its own camera, which the scriptable pipeline
// does not show. Make it a screen overlay above the game UI and give its RawImage
// the texture we draw into.
static bool ShowOnScreen(void* rectTransform, void* rawImageObject, RenderTexture* texture)
{
	using Get = void* (*)(void*, void*);
	using SetInt = void (*)(void*, int, void*);
	using SetTexture = void (*)(void*, void*, void*);
	static auto parentOf = Unity6::Resolve<Get>(_("Transform"), _("get_parent"), 0, _("UnityEngine"));
	static auto objectOf = Unity6::Resolve<Get>(_("Component"), _("get_gameObject"), 0, _("UnityEngine"));
	static auto renderMode = Unity6::Resolve<SetInt>(_("Canvas"), _("set_renderMode"), 1, _("UnityEngine"));
	static auto sortingOrder = Unity6::Resolve<SetInt>(_("Canvas"), _("set_sortingOrder"), 1, _("UnityEngine"));
	static auto setTexture = Unity6::Resolve<SetTexture>(_("RawImage"), _("set_texture"), 1, _("UnityEngine.UI"));
	if (!parentOf || !objectOf || !renderMode || !sortingOrder || !setTexture)
		return MenuFail("ShowOnScreen", __LINE__, "!parentOf || !objectOf || !renderMode || !sortingOrder || !setTexture");

	// the canvas sits on the image's own object or one of its parents
	void* canvas = nullptr;
	for (void* node = rectTransform; Memory::IsValidCheck(node) && !Memory::IsValidCheck(canvas); node = parentOf(node, nullptr))
	{
		if (void* object = objectOf(node, nullptr))
			canvas = (void*)GameObject::GetGameObjectComponent2((uintptr_t)object, _("Canvas"), _("UnityEngine"));
	}
	void* image = (void*)GameObject::GetGameObjectComponent2((uintptr_t)rawImageObject, _("RawImage"), _("UnityEngine.UI"));
	if (!Memory::IsValidCheck(canvas) || !Memory::IsValidCheck(image))
		return MenuFail("ShowOnScreen", __LINE__, "!Memory::IsValidCheck(canvas) || !Memory::IsValidCheck(image)");

	renderMode(canvas, 0, nullptr); // RenderMode.ScreenSpaceOverlay
	sortingOrder(canvas, 32767, nullptr);
	setTexture(image, texture, nullptr);
	return true;
}

bool UnityImGui::InitImGuiUnity(Camera* camera)
{
	if (!Memory::IsValidCheck(camera))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(camera)");
	}


	auto& io = ImGui::GetIO();

	io.BackendRendererName = _("UI");
	io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;

	io.BackendFlags |= ImGuiBackendFlags_HasMouseCursors;
	io.BackendFlags |= ImGuiBackendFlags_HasSetMousePos;
	io.ClipboardUserData = nullptr;

	io.IniFilename = NULL;

	_vertexAttributes.clear();
	_vertexAttributes.reserve(3);

	VertexAttributeDescriptor attr = {
	(VertexAttribute::Position),     // attribute_k__BackingField
	(VertexAttributeFormat::Float32), // format_k__BackingField
	2,                                // dimension_k__BackingField
	0                                 // stream_k__BackingField
	};

	_vertexAttributes.emplace_back(attr);


	attr.attribute_k__BackingField = VertexAttribute::TexCoord0;
	attr.format_k__BackingField = VertexAttributeFormat::Float32;
	attr.dimension_k__BackingField = 2;
	attr.stream_k__BackingField = 0;

	_vertexAttributes.emplace_back(attr);

	attr.attribute_k__BackingField = VertexAttribute::TexCoord1;
	attr.format_k__BackingField = VertexAttributeFormat::UInt32;
	attr.dimension_k__BackingField = 1;
	attr.stream_k__BackingField = 0;

	_vertexAttributes.emplace_back(attr);

	_textureID = Shader::PropertyToID(UnityString::New(_("_Texture")));

	_materialProperties = MaterialPropertyBlock::New();
	if (!Memory::IsValidCheck(_materialProperties))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(_materialProperties)");
	}

	_materialProperties->ctor();


	_materialProperties = (MaterialPropertyBlock*)UnsafeUtility::PinGCObjectAndGetAddress(
		_materialProperties, &g_materialPropertiesGcHandle);
	if (!Memory::IsValidCheck(_materialProperties))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(_materialProperties)");
	}


	auto type_o = FromClass(_("Shader"), _("UnityEngine"));

	_commandBuffer = CommandBuffer::New();
	if (!Memory::IsValidCheck(_commandBuffer))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(_commandBuffer)");
	}
	_commandBuffer->ctor();

	_commandBuffer = (CommandBuffer*)UnsafeUtility::PinGCObjectAndGetAddress(_commandBuffer, &g_commandBufferGcHandle);
	if (!Memory::IsValidCheck(_commandBuffer))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(_commandBuffer)");
	}

	_commandBuffer->SetName(UnityString::New(_("System.GUI")));

	if (!InitializeRenderResources())
		return MenuFail("InitImGuiUnity", __LINE__, "!InitializeRenderResources()");

	prevRect = camera->GetPixelRect();

	auto gameobject_type = FromClass(_("GameObject"), _("UnityEngine"));
	auto renderTexture_type = FromClass(_("RenderTexture"), _("UnityEngine"));
	if (!gameobject_type || !renderTexture_type)
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!gameobject_type || !renderTexture_type");
	}

	auto gmo = Core::MenuBundle->LoadAsset_2<GameObject>(_("Assets/AssetBundleData/SystemUI.prefab"), gameobject_type);
	if (!Memory::IsValidCheck(gmo))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(gmo)");
	}

	_renderTexture =
		Core::MenuBundle->LoadAsset_2<RenderTexture>(_("Assets/AssetBundleData/RenderTexture.renderTexture"), renderTexture_type);
	if (!Memory::IsValidCheck(_renderTexture))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(_renderTexture)");
	}

	auto instance = Object::Instantiate((Object*)gmo);
	if (!Memory::IsValidCheck(instance))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(instance)");
	}
	instance = (Object*)UnsafeUtility::PinGCObjectAndGetAddress(instance, &g_systemUiGcHandle);
	if (!Memory::IsValidCheck(instance))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(instance)");
	}
	DontDestroyOnLoad(instance);
	_uiRoot = instance;

	auto rawImage = GameObject().Find(UnityString::New(_("RawImageUI")));
	if (!Memory::IsValidCheck(rawImage))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(rawImage)");
	}

	_rectTransform = (RectTransform*)GameObject::GetGameObjectComponent2((uintptr_t)rawImage, _("RectTransform"), _("UnityEngine"));
	if (!Memory::IsValidCheck(_rectTransform))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(_rectTransform)");
	}

	auto uiCamObj = GameObject().Find(UnityString::New(_("CameraUI")));
	if (!Memory::IsValidCheck(uiCamObj))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(uiCamObj)");
	}

	_cameraUI = (Camera*)GameObject::GetGameObjectComponent2((uintptr_t)uiCamObj, _("Camera"), _("UnityEngine"));
	if (!Memory::IsValidCheck(_cameraUI))
	{
		return MenuFail("InitImGuiUnity", __LINE__, "!Memory::IsValidCheck(_cameraUI)");
	}

	if (!ShowOnScreen(_rectTransform, rawImage, _renderTexture))
		return MenuFail("InitImGuiUnity", __LINE__, "!ShowOnScreen(_rectTransform, rawImage, _renderTexture)");

	// the prefab camera targets the same texture and would clear it after we draw
	using SetEnabled = void (*)(void*, bool, void*);
	static auto setEnabled = Unity6::Resolve<SetEnabled>(_("Behaviour"), _("set_enabled"), 1, _("UnityEngine"));
	if (!setEnabled)
		return MenuFail("InitImGuiUnity", __LINE__, "Behaviour.set_enabled missing");
	setEnabled(_cameraUI, false, nullptr);

	AdjustRenderSize(prevRect.wid, prevRect.hei);

	return true;
}

void UnityImGui::Shutdown()
{
	if (Memory::IsValidCheck(_cameraUI) && Memory::IsValidCheck(_commandBuffer))
		RemoveCommandBuffer(_cameraUI, 20, _commandBuffer);
	if (Memory::IsValidCheck(_commandBuffer))
		_commandBuffer->Clear();
	if (Memory::IsValidCheck(_renderTexture))
		_renderTexture->Release();

	if (ImGui::GetCurrentContext())
		ImGui::GetIO().Fonts->SetTexID(ImTextureID{});

	if (Memory::IsValidCheck(_uiRoot))
		Object::DestroyImmediate(_uiRoot);
	if (Memory::IsValidCheck(_material))
		Object::DestroyImmediate(reinterpret_cast<Object*>(_material));
	if (Memory::IsValidCheck(_mesh))
		Object::DestroyImmediate(reinterpret_cast<Object*>(_mesh));
	if (Memory::IsValidCheck(_atlasTexture))
		Object::DestroyImmediate(reinterpret_cast<Object*>(_atlasTexture));

	FreeGcHandle(g_attributeArrayGcHandle);
	FreeGcHandle(_atlasTextureGcHandle);
	FreeGcHandle(g_systemUiGcHandle);
	FreeGcHandle(g_commandBufferGcHandle);
	FreeGcHandle(g_materialPropertiesGcHandle);
	FreeGcHandle(g_meshGcHandle);
	FreeGcHandle(g_materialGcHandle);
	FreeGcHandle(g_shaderGcHandle);

	g_attributeArray = nullptr;
	_uiRoot = nullptr;
	_renderTexture = nullptr;
	_cameraUI = nullptr;
	_rectTransform = nullptr;
	_commandBuffer = nullptr;
	_materialProperties = nullptr;
	_atlasTexture = nullptr;
	_mesh = nullptr;
	_material = nullptr;
	_shader = nullptr;
	_vertexAttributes.clear();
}

static void ImGui_ImplWin32_AddKeyEvent(ImGuiIO& io, ImGuiKey key, bool down, int native_keycode, int native_scancode = -1)
{
	io.AddKeyEvent(key, down);
	io.SetKeyEventNativeData(key, native_keycode, native_scancode); // To support legacy indexing (<1.87 user code)
	IM_UNUSED(native_scancode);
}

ImGuiKey KeyCodeToImGuiKey(KeyCode key)
{
	switch (key)
	{
	case KeyCode::tab: return ImGuiKey_Tab;
	case KeyCode::leftarrow: return ImGuiKey_LeftArrow;
	case KeyCode::rightarrow: return ImGuiKey_RightArrow;
	case KeyCode::uparrow: return ImGuiKey_UpArrow;
	case KeyCode::downarrow: return ImGuiKey_DownArrow;
	case KeyCode::pageup: return ImGuiKey_PageUp;
	case KeyCode::pagedown: return ImGuiKey_PageDown;
	case KeyCode::home: return ImGuiKey_Home;
	case KeyCode::end: return ImGuiKey_End;
	case KeyCode::insert: return ImGuiKey_Insert;
	case KeyCode::Delete: return ImGuiKey_Delete;
	case KeyCode::backspace: return ImGuiKey_Backspace;
	case KeyCode::space: return ImGuiKey_Space;
	case KeyCode::Return: return ImGuiKey_Enter;
	case KeyCode::escape: return ImGuiKey_Escape;
	case KeyCode::quote: return ImGuiKey_Apostrophe;
	case KeyCode::comma: return ImGuiKey_Comma;
	case KeyCode::minus: return ImGuiKey_Minus;
	case KeyCode::period: return ImGuiKey_Period;
	case KeyCode::slash: return ImGuiKey_Slash;
	case KeyCode::semicolon: return ImGuiKey_Semicolon;
	case KeyCode::equals: return ImGuiKey_Equal;
	case KeyCode::leftbracket: return ImGuiKey_LeftBracket;
	case KeyCode::backslash: return ImGuiKey_Backslash;
	case KeyCode::rightbracket: return ImGuiKey_RightBracket;
	case KeyCode::backquote: return ImGuiKey_GraveAccent;
	case KeyCode::capslock: return ImGuiKey_CapsLock;
	case KeyCode::scrolllock: return ImGuiKey_ScrollLock;
	case KeyCode::numlock: return ImGuiKey_NumLock;
	case KeyCode::print: return ImGuiKey_PrintScreen;
	case KeyCode::Break: return ImGuiKey_Pause;

	case KeyCode::keypad0: return ImGuiKey_Keypad0;
	case KeyCode::keypad1: return ImGuiKey_Keypad1;
	case KeyCode::keypad2: return ImGuiKey_Keypad2;
	case KeyCode::keypad3: return ImGuiKey_Keypad3;
	case KeyCode::keypad4: return ImGuiKey_Keypad4;
	case KeyCode::keypad5: return ImGuiKey_Keypad5;
	case KeyCode::keypad6: return ImGuiKey_Keypad6;
	case KeyCode::keypad7: return ImGuiKey_Keypad7;
	case KeyCode::keypad8: return ImGuiKey_Keypad8;
	case KeyCode::keypad9: return ImGuiKey_Keypad9;
	case KeyCode::keypadperiod: return ImGuiKey_KeypadDecimal;
	case KeyCode::keypaddivide: return ImGuiKey_KeypadDivide;
	case KeyCode::keypadmultiply: return ImGuiKey_KeypadMultiply;
	case KeyCode::keypadminus: return ImGuiKey_KeypadSubtract;
	case KeyCode::keypadplus: return ImGuiKey_KeypadAdd;
	case KeyCode::keypadenter: return ImGuiKey_KeypadEnter;

	case KeyCode::leftshift: return ImGuiKey_LeftShift;
	case KeyCode::rightshift: return ImGuiKey_RightShift;
	case KeyCode::leftcontrol: return ImGuiKey_LeftCtrl;
	case KeyCode::rightcontrol: return ImGuiKey_RightCtrl;
	case KeyCode::leftalt: return ImGuiKey_LeftAlt;
	case KeyCode::rightalt: return ImGuiKey_RightAlt;

	case KeyCode::zero: return ImGuiKey_0;
	case KeyCode::one: return ImGuiKey_1;
	case KeyCode::two: return ImGuiKey_2;
	case KeyCode::three: return ImGuiKey_3;
	case KeyCode::four: return ImGuiKey_4;
	case KeyCode::five: return ImGuiKey_5;
	case KeyCode::six: return ImGuiKey_6;
	case KeyCode::seven: return ImGuiKey_7;
	case KeyCode::eight: return ImGuiKey_8;
	case KeyCode::nine: return ImGuiKey_9;

	case KeyCode::a: return ImGuiKey_A;
	case KeyCode::b: return ImGuiKey_B;
	case KeyCode::c: return ImGuiKey_C;
	case KeyCode::d: return ImGuiKey_D;
	case KeyCode::e: return ImGuiKey_E;
	case KeyCode::f: return ImGuiKey_F;
	case KeyCode::g: return ImGuiKey_G;
	case KeyCode::h: return ImGuiKey_H;
	case KeyCode::i: return ImGuiKey_I;
	case KeyCode::j: return ImGuiKey_J;
	case KeyCode::k: return ImGuiKey_K;
	case KeyCode::l: return ImGuiKey_L;
	case KeyCode::m: return ImGuiKey_M;
	case KeyCode::n: return ImGuiKey_N;
	case KeyCode::o: return ImGuiKey_O;
	case KeyCode::p: return ImGuiKey_P;
	case KeyCode::q: return ImGuiKey_Q;
	case KeyCode::r: return ImGuiKey_R;
	case KeyCode::s: return ImGuiKey_S;
	case KeyCode::t: return ImGuiKey_T;
	case KeyCode::u: return ImGuiKey_U;
	case KeyCode::v: return ImGuiKey_V;
	case KeyCode::w: return ImGuiKey_W;
	case KeyCode::x: return ImGuiKey_X;
	case KeyCode::y: return ImGuiKey_Y;
	case KeyCode::z: return ImGuiKey_Z;

	case KeyCode::f1: return ImGuiKey_F1;
	case KeyCode::f2: return ImGuiKey_F2;
	case KeyCode::f3: return ImGuiKey_F3;
	case KeyCode::f4: return ImGuiKey_F4;
	case KeyCode::f5: return ImGuiKey_F5;
	case KeyCode::f6: return ImGuiKey_F6;
	case KeyCode::f7: return ImGuiKey_F7;
	case KeyCode::f8: return ImGuiKey_F8;
	case KeyCode::f9: return ImGuiKey_F9;
	case KeyCode::f10: return ImGuiKey_F10;
	case KeyCode::f11: return ImGuiKey_F11;
	case KeyCode::f12: return ImGuiKey_F12;

	default: return ImGuiKey_None;
	}
}

void UnityImGui::ImGui_NewFrame(ImGuiIO& io)
{
	if (!Memory::IsValidCheck(_cameraUI))
		return;

	// prepare frame

	io.DeltaTime = Time::GetUnscaledDeltaTime();

	auto rect = _cameraUI->GetPixelRect();
	io.DisplaySize = ImVec2{ rect.wid, rect.hei };

	auto mousePos = Input().GetMousePosition();

	io.MousePos = ScreenToImgui2({ mousePos.x, mousePos.y });

	io.AddMouseWheelEvent(0.f, 0.f);

	io.MouseDown[0] = Input::GetMouseButton(0);
	io.MouseDown[1] = Input::GetMouseButton(1);
	io.MouseDown[2] = Input::GetMouseButton(2);
	//Log("\n Mouse 0: %d", io.MouseDown[0]);

	io.AddKeyEvent(ImGuiMod_Ctrl, Input::GetKey(leftcontrol) || Input::GetKey(rightcontrol));
	io.AddKeyEvent(ImGuiMod_Shift, Input::GetKey(leftshift) || Input::GetKey(rightshift));
	io.AddKeyEvent(ImGuiMod_Alt, Input::GetKey(leftalt) || Input::GetKey(rightalt));
	io.AddKeyEvent(ImGuiMod_Super, Input::GetKey(KeyCode::leftwindows) || Input::GetKey(KeyCode::rightwindows));

	for (int i{ 0 }; i < KeyCode::mouse0; i++) {
		const bool is_key_down = Input::GetKey(i);

		const ImGuiKey key = KeyCodeToImGuiKey((KeyCode)i);
		if (key != ImGuiKey_None)
			ImGui_ImplWin32_AddKeyEvent(io, key, is_key_down, i);

		// key events alone never fill a text box; it needs the character too
		if (!io.KeyCtrl && !io.KeyAlt && Input::GetKeyDown(i))
		{
			const bool shift = Input::GetKey(KeyCode::leftshift) || Input::GetKey(KeyCode::rightshift);
			if (const char typed = Input::TranslateCharFor(i, shift))
				io.AddInputCharacter(static_cast<unsigned int>(typed));
		}
	}
}
void* FindObjectsByTypeInternal(uintptr_t* type, FindObjectsInactive findObjectsInactive,
	FindObjectsSortMode sortMode)
{
	using Fn = void* (*)(uintptr_t*, FindObjectsInactive, FindObjectsSortMode, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Object"), _("FindObjectsByType"), 3, _("UnityEngine"));
	return fn && type ? fn(type, findObjectsInactive, sortMode, nullptr) : nullptr;
}

template <typename T>
static Array<T>* FindObjectsByType(uintptr_t* type, FindObjectsInactive findObjectsInactive,
	FindObjectsSortMode sortMode)
{
	return (Array<T>*)FindObjectsByTypeInternal(type, findObjectsInactive, sortMode);
}

struct CPostProcessLayer
{
};

void FixPostprocessingUnityBug()
{
	auto postProcessLayer_type = FromClass(_("PostProcessLayer"), _("UnityEngine.Rendering.PostProcessing"));

	auto layers = FindObjectsByType< CPostProcessLayer*>(
		postProcessLayer_type, FindObjectsInactive::Include, FindObjectsSortMode::None);
	if (!Memory::IsValidCheck(layers))
		return;

	for (size_t i = 0; i < layers->GetSize(); i++)
	{
		auto layer = layers->Get(i);

		Memory::write<bool>((uintptr_t)layer + 0xB5, false);
	}
}

static const Matrix4x4 identityMatrix = {
	{1.f, 0.f, 0.f, 0.f},
	{0.f, 1.f, 0.f, 0.f},
	{0.f, 0.f, 1.f, 0.f},
	{0.f, 0.f, 0.f, 1.f},
};

Matrix4x4 Ortho(float left, float right, float bottom, float top, float zNear, float zFar)
{
	Matrix4x4 data{};
	using Fn = void (*)(float, float, float, float, float, float, Matrix4x4*, void*);
	static auto fn = Unity6::Resolve<Fn>(
		_("Matrix4x4"), _("Ortho_Injected"), 7, _("UnityEngine"));
	if (fn) fn(left, right, bottom, top, zNear, zFar, &data, nullptr);
	return data;
}


// transparent, so only the menu shows over the game
static void ClearTarget(CommandBuffer* commandBuffer)
{
	using Fn = void (*)(CommandBuffer*, bool, bool, const float*, void*);
	static auto fn = Unity6::Resolve<Fn>(_("CommandBuffer"), _("ClearRenderTarget"), 3, _("UnityEngine.Rendering"));
	static const float transparent[4] = { 0.f, 0.f, 0.f, 0.f };
	if (fn) fn(commandBuffer, true, true, transparent, nullptr);
}

// draw into the texture the prefab's canvas shows
static void ExecuteInto(RenderTexture* target, CommandBuffer* commandBuffer)
{
	using SetTarget = void (*)(RenderTexture*, void*);
	using Execute = void (*)(CommandBuffer*, void*);
	static auto setTarget = Unity6::ResolveOverload<SetTarget>(_("Graphics"), _("SetRenderTarget"), 1, 0, _("rt"), _("UnityEngine"));
	static auto execute = Unity6::Resolve<Execute>(_("Graphics"), _("ExecuteCommandBuffer"), 1, _("UnityEngine"));
	if (!setTarget || !execute)
		return;

	setTarget(target, nullptr);
	execute(commandBuffer, nullptr);
	setTarget(nullptr, nullptr);
}

void CreateDrawCommands(CommandBuffer* commandBuffer, ImDrawData* draw_data, Vector2 fbSize)
{
	uintptr_t prevTextureId = 0;
	vec4_t   clipOffset =
		vec4_t(draw_data->DisplayPos.x, draw_data->DisplayPos.y, draw_data->DisplayPos.x, draw_data->DisplayPos.y);

	vec4_t clipScale = vec4_t(draw_data->FramebufferScale.x, draw_data->FramebufferScale.y,
		draw_data->FramebufferScale.x, draw_data->FramebufferScale.y);

	auto rect = Rect{ 0.f, 0.f, fbSize.x, fbSize.y };
	ClearTarget(commandBuffer);
	commandBuffer->SetViewport(&rect);

	auto mTran = Matrix4x4::Translate(Vector3(0.5f / fbSize.x, 0.5f / fbSize.y, 0.f));


	auto mOrtho = Ortho(0.f, fbSize.x, fbSize.y, 0.f, 0.f, 1.f);
	// Small adjustment to improve text.

	commandBuffer->SetViewProjectionMatrices(&mTran, &mOrtho);

	int subOf = 0;
	for (int n = 0, nMax = draw_data->CmdListsCount; n < nMax; ++n)
	{
		auto drawList = draw_data->CmdLists[n];

		for (int i = 0, iMax = drawList->CmdBuffer.Size; i < iMax; ++i, ++subOf)
		{
			auto drawCmd = drawList->CmdBuffer[i];

			// Project scissor rectangle into framebuffer space and skip if fully outside.

			vec4_t clipSize =
				vec4_t{ drawCmd.ClipRect.x, drawCmd.ClipRect.y, drawCmd.ClipRect.z, drawCmd.ClipRect.w } - clipOffset;
			vec4_t clip = vec4_t::Scale(clipSize, clipScale);

			if (clip.x >= fbSize.x || clip.y >= fbSize.y || clip.z < 0.f || clip.w < 0.f)
				continue;

			// set shader property for texture
			_materialProperties->SetTexture(_textureID, (Texture*)drawCmd.TextureId);

			auto clipRect = Rect{ clip.x, fbSize.y - clip.w, clip.z - clip.x, clip.w - clip.y };

			commandBuffer->EnableScissorRect(&clipRect); // Invert y.
			commandBuffer->DrawMesh(_mesh, (Matrix4x4*)&identityMatrix, _material, subOf, -1, _materialProperties);
		}
	}
	commandBuffer->DisableScissorRect();
}

void UpdateMesh(ImDrawData* draw_data)
{
	struct MeshDataArray
	{
		void** pointers;
		int length;
		int padding;
	};

	using Datas = void (*)(void**, int);
	using VertexParams = void (*)(void*, int, const void*, int);
	using IndexParams = void (*)(void*, int, IndexFormat);
	using VertexPtr = void* (*)(void*, int);
	using VertexSize = uint64_t (*)(void*, int);
	using IndexPtr = void* (*)(void*);
	using IndexSize = uint64_t (*)(void*);
	using SubMeshCount = void (*)(void*, int);
	using SubMesh = void (*)(void*, int, const CSubMeshDescriptor*, MeshUpdateFlags);
	using Apply = void (*)(uintptr_t, void*, MeshUpdateFlags);

	static const auto createDatas = reinterpret_cast<Datas>(detail::resolve_icall(_("UnityEngine.Mesh/MeshDataArray::CreateNewMeshDatas(System.IntPtr*,System.Int32)")));
	static const auto releaseDatas = reinterpret_cast<Datas>(detail::resolve_icall(_("UnityEngine.Mesh/MeshDataArray::ReleaseMeshDatas(System.IntPtr*,System.Int32)")));
	static const auto applyDatas = reinterpret_cast<Apply>(detail::resolve_icall(_("UnityEngine.Mesh/MeshDataArray::ApplyToMeshImpl_Injected(System.IntPtr,System.IntPtr,UnityEngine.Rendering.MeshUpdateFlags)")));
	static const auto setVertexParams = reinterpret_cast<VertexParams>(detail::resolve_icall(_("UnityEngine.Mesh/MeshData::SetVertexBufferParamsFromPtr(System.IntPtr,System.Int32,System.IntPtr,System.Int32)")));
	static const auto setIndexParams = reinterpret_cast<IndexParams>(detail::resolve_icall(_("UnityEngine.Mesh/MeshData::SetIndexBufferParamsImpl(System.IntPtr,System.Int32,UnityEngine.Rendering.IndexFormat)")));
	static const auto getVertexDataPtr = reinterpret_cast<VertexPtr>(detail::resolve_icall(_("UnityEngine.Mesh/MeshData::GetVertexDataPtr(System.IntPtr,System.Int32)")));
	static const auto getVertexDataSize = reinterpret_cast<VertexSize>(detail::resolve_icall(_("UnityEngine.Mesh/MeshData::GetVertexDataSize(System.IntPtr,System.Int32)")));
	static const auto getIndexDataPtr = reinterpret_cast<IndexPtr>(detail::resolve_icall(_("UnityEngine.Mesh/MeshData::GetIndexDataPtr(System.IntPtr)")));
	static const auto getIndexDataSize = reinterpret_cast<IndexSize>(detail::resolve_icall(_("UnityEngine.Mesh/MeshData::GetIndexDataSize(System.IntPtr)")));
	static const auto setSubMeshCount = reinterpret_cast<SubMeshCount>(detail::resolve_icall(_("UnityEngine.Mesh/MeshData::SetSubMeshCount(System.IntPtr,System.Int32)")));
	static const auto setSubMesh = reinterpret_cast<SubMesh>(detail::resolve_icall(_("UnityEngine.Mesh/MeshData::SetSubMeshImpl_Injected(System.IntPtr,System.Int32,UnityEngine.Rendering.SubMeshDescriptor&,UnityEngine.Rendering.MeshUpdateFlags)")));

	if (!draw_data || !Memory::IsValidCheck(_mesh) ||
		!createDatas || !releaseDatas || !applyDatas || !setVertexParams || !setIndexParams ||
		!getVertexDataPtr || !getVertexDataSize || !getIndexDataPtr || !getIndexDataSize ||
		!setSubMeshCount || !setSubMesh)
	{
		return (void)MenuFail("UpdateMesh", __LINE__, "!draw_data || !Memory::IsValidCheck(_mesh) || !createDatas || !releaseDatas || !applyDatas || !setVertexParams || !setIndexParams || !getVertexDataPtr || !getVe");
	}

	int subMeshCount = 0;

	for (int n = 0, nMax = draw_data->CmdListsCount; n < nMax; ++n)
	{
		subMeshCount += draw_data->CmdLists[n]->CmdBuffer.Size;
	}

	if (subMeshCount <= 0 || draw_data->TotalVtxCount <= 0 || draw_data->TotalIdxCount <= 0)
		return (void)MenuFail("UpdateMesh", __LINE__, "subMeshCount <= 0 || draw_data->TotalVtxCount <= 0 || draw_data->TotalIdxCount <= 0");

	if (!g_attributeArray)
	{
		auto descriptorClass = il2cpp::FindClass(_("VertexAttributeDescriptor"), _("UnityEngine.Rendering"));
		if (!Memory::IsValidCheck(descriptorClass))
		{
			return (void)MenuFail("UpdateMesh", __LINE__, "!Memory::IsValidCheck(descriptorClass)");
		}
		g_attributeArray = reinterpret_cast<il2cppArray<VertexAttributeDescriptor>*>(
			detail::new_array(descriptorClass, _vertexAttributes.size()));
		if (!Memory::IsValidCheck(g_attributeArray) || g_attributeArray->m_uMaxLength != _vertexAttributes.size())
		{
			g_attributeArray = nullptr;
			return (void)MenuFail("UpdateMesh", __LINE__, "!Memory::IsValidCheck(g_attributeArray) || g_attributeArray->m_uMaxLength != _vertexAttributes.size()");
		}
		safe_memcpy(
			reinterpret_cast<void*>(g_attributeArray->GetData()),
			_vertexAttributes.data(),
			_vertexAttributes.size() * sizeof(VertexAttributeDescriptor));
		g_attributeArray = reinterpret_cast<il2cppArray<VertexAttributeDescriptor>*>(
			UnsafeUtility::PinGCObjectAndGetAddress(g_attributeArray, &g_attributeArrayGcHandle));
		if (!g_attributeArray)
			return (void)MenuFail("UpdateMesh", __LINE__, "!g_attributeArray");
	}

	MeshDataArray meshDataArray{};
	void* slot[1] = {};
	createDatas(slot, 1);
	meshDataArray.pointers = slot;
	meshDataArray.length = 1;
	if (!meshDataArray.pointers || meshDataArray.length != 1 || !meshDataArray.pointers[0])
	{
		if (meshDataArray.pointers)
			releaseDatas(slot, 1);
		return (void)MenuFail("UpdateMesh", __LINE__, "meshDataArray.pointers");
	}

	void* meshData = meshDataArray.pointers[0];
	setVertexParams(meshData, draw_data->TotalVtxCount, reinterpret_cast<const void*>(g_attributeArray->GetData()), static_cast<int>(g_attributeArray->m_uMaxLength));
	setIndexParams(meshData, draw_data->TotalIdxCount, IndexFormat::UInt16);

	void* vertexDestination = getVertexDataPtr(meshData, 0);
	void* indexDestination = getIndexDataPtr(meshData);
	const uint64_t vertexCapacity = getVertexDataSize(meshData, 0);
	const uint64_t indexCapacity = getIndexDataSize(meshData);
	const uint64_t requiredVertexBytes = static_cast<uint64_t>(draw_data->TotalVtxCount) * sizeof(ImDrawVert);
	const uint64_t requiredIndexBytes = static_cast<uint64_t>(draw_data->TotalIdxCount) * sizeof(ImDrawIdx);

	if (!vertexDestination || !indexDestination ||
		vertexCapacity < requiredVertexBytes || indexCapacity < requiredIndexBytes)
	{
		releaseDatas(slot, 1);
		return (void)MenuFail("UpdateMesh", __LINE__, "!vertexDestination || !indexDestination || vertexCapacity < requiredVertexBytes || indexCapacity < requiredIndexBytes");
	}

	int vtxOf = 0;
	int idxOf = 0;

	std::vector<CSubMeshDescriptor> descriptors{};
	descriptors.reserve(subMeshCount);

	for (int n = 0, nMax = draw_data->CmdListsCount; n < nMax; ++n)
	{
		auto drawList = draw_data->CmdLists[n];

		safe_memcpy(
			reinterpret_cast<uint8_t*>(vertexDestination) + static_cast<size_t>(vtxOf) * sizeof(ImDrawVert),
			drawList->VtxBuffer.Data,
			static_cast<size_t>(drawList->VtxBuffer.Size) * sizeof(ImDrawVert));
		safe_memcpy(
			reinterpret_cast<uint8_t*>(indexDestination) + static_cast<size_t>(idxOf) * sizeof(ImDrawIdx),
			drawList->IdxBuffer.Data,
			static_cast<size_t>(drawList->IdxBuffer.Size) * sizeof(ImDrawIdx));

		// Define subMeshes.
		for (int i = 0, iMax = drawList->CmdBuffer.Size; i < iMax; ++i)
		{
			auto cmd = drawList->CmdBuffer[i];


			CSubMeshDescriptor descriptor{
				.bounds = Boundss{Vector3{0, 0, 0}, Vector3{0,0,0}},
				.topology = MeshTopology::Triangles,
				.indexStart = idxOf + (int)cmd.IdxOffset,
				.indexCount = (int)cmd.ElemCount,
				.baseVertex = vtxOf + (int)cmd.VtxOffset,
			};

			descriptors.emplace_back(descriptor);
		}

		vtxOf += drawList->VtxBuffer.Size;
		idxOf += drawList->IdxBuffer.Size;
	}

	setSubMeshCount(meshData, static_cast<int>(descriptors.size()));
	for (size_t i = 0; i < descriptors.size(); ++i)
		setSubMesh(meshData, static_cast<int>(i), &descriptors[i], NoMeshChecks);

	applyDatas(Memory::read<uintptr_t>(reinterpret_cast<uintptr_t>(_mesh) + 0x10), slot[0], NoMeshChecks);
	releaseDatas(slot, 1);
	_prevSubMeshCount = subMeshCount;
}

void UnityImGui::RenderCustomDrawData(ImDrawData* draw_data, Camera* mainCam)
{
	if (!draw_data || !Memory::IsValidCheck(mainCam) ||
		!Memory::IsValidCheck(_commandBuffer) || !Memory::IsValidCheck(_mesh) ||
		!Memory::IsValidCheck(_material) || !Memory::IsValidCheck(_materialProperties))
		return (void)MenuFail("RenderCustomDrawData", __LINE__, "!draw_data || !Memory::IsValidCheck(mainCam) || !Memory::IsValidCheck(_commandBuffer) || !Memory::IsValidCheck(_mesh) || !Memory::IsValidCheck(_material) || !Me");

	_commandBuffer->Clear();

	auto cached = Memory::read<uintptr_t>(_mesh + 0x10);

	if (cached == 0)
	{
		// cigan ukradl renderer
		// delay nez se znova nahodi kvuli bramboram
		static float timer = 0.f;

		if (timer > 3.f)
		{
			InitializeRenderResources();

			timer = 0.f;
		}
		else
		{
			timer += Time::GetDeltaTime();
		}

		return;
	}

	auto rect = mainCam->GetPixelRect();

	if (rect.wid != prevRect.wid || rect.hei != prevRect.hei)
	{
		AdjustRenderSize(rect.wid, rect.hei);
		prevRect = rect;
	}


	auto    scall = (draw_data->DisplaySize * draw_data->FramebufferScale);
	Vector2 fbOSize(scall.x, scall.y);

	// Avoid rendering when minimized.
	if (fbOSize.x <= 0.f || fbOSize.y <= 0.f)
		return;

	// nothing to draw this frame: still wipe the texture, or the last frame stays on screen
	if (draw_data->TotalVtxCount == 0)
	{
		ClearTarget(_commandBuffer);
		ExecuteInto(_renderTexture, _commandBuffer);
		return;
	}

	UpdateMesh(draw_data);

	CreateDrawCommands(_commandBuffer, draw_data, fbOSize);
	ExecuteInto(_renderTexture, _commandBuffer);
}

void Material::SetFloat(UnityString* name, float value)
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void(*)(void* UnityString, float);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Material"), _("SetFloat"), 2, _(""), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, name, &value);
}

ImVec4 HexToColorVec4(unsigned int hex_color, float alpha)
{
	ImVec4 color;

	color.x = ((hex_color >> 16) & 0xFF) / 255.0f;
	color.y = ((hex_color >> 8) & 0xFF) / 255.0f;
	color.z = (hex_color & 0xFF) / 255.0f;
	color.w = alpha;

	return color;
}

void UnityImGui::SetupFonts()
{
	ImGui::StyleColorsDark( );

	ImFontConfig font_cfg{ };

	font_cfg.FontDataOwnedByAtlas = false;
	font_cfg.PixelSnapH = true;

	static ImVector<ImWchar> ranges;
	ImFontGlyphRangesBuilder builder;

	static const ImWchar rrr[] = {
		0x0020,
		0x00FF,
		0x0100,
		0x024F,
		0,
	};

	builder.AddRanges(rrr);
	builder.AddRanges( ImGui::GetIO( ).Fonts->GetGlyphRangesJapanese());              
	builder.AddRanges( ImGui::GetIO( ).Fonts->GetGlyphRangesCyrillic());                
	builder.AddRanges( ImGui::GetIO( ).Fonts->GetGlyphRangesChineseSimplifiedCommon()); 	
	builder.BuildRanges(&ranges);

	defaultFont =  ImGui::GetIO().Fonts->AddFontFromMemoryTTF(tahoma_font, sizeof(tahoma_font), 12.f, &font_cfg, ranges.Data);
	fonts::esp = ImGui::GetIO().Fonts->AddFontFromMemoryTTF(lana_pixel_font, sizeof(lana_pixel_font), 13.f, &font_cfg, ranges.Data);

	ImGui::GetIO( ).Fonts->Build( );

	ImFontConfig cfg;
	cfg.FontDataOwnedByAtlas = false;

	auto& io = ImGui::GetIO( );

	font = io.Fonts->AddFontFromMemoryTTF( fontbinary, sizeof( fontbinary ), 16, &cfg );
	fontb = io.Fonts->AddFontFromMemoryTTF( fontboldbinary, sizeof( fontboldbinary ), 16, &cfg );
	const static ImWchar icons_ranges[ ] = { 0x1 + 1000, 0x1 + 5881, 0 };
	icons = io.Fonts->AddFontFromMemoryTTF( iconsbinary, sizeof( iconsbinary ), 16, &cfg, icons_ranges );
	icons12 = io.Fonts->AddFontFromMemoryTTF( iconsbinary, sizeof( iconsbinary ), 12, &cfg, icons_ranges );
	icons14 = io.Fonts->AddFontFromMemoryTTF( iconsbinary, sizeof( iconsbinary ), 14, &cfg, icons_ranges );
}

void Renderer::RenderTextOutline(ImVec2 pos, ImColor color, ImColor outlineColor, const char* text)
{
	outlineColor.Value.w = color.Value.w;

	auto g = ImGui::GetBackgroundDrawList();
	auto font = ImGui::GetFont();

	float offset = 1.f;

	/*using namespace SettingsData;
	if (settings->visuals.general.BiggerESPFont)
	{
		offset = 1.2f;
	}*/

	auto fntSize = ImGui::GetFont()->FontSize;

	const auto shadow = CColor::black(color.Value.w);

	//	ImGui::GetBackgroundDrawList()->AddText(pos + ImVec2(1.f, 1.f), ImColor(shadow.r, shadow.g, shadow.b, shadow.a), text);
	//	ImGui::GetBackgroundDrawList()->AddText(pos, color, text);

		// g->AddText(font, fntSize + 2.f, ImVec2(pos.x - 1.f, pos.y - 1.f), outlineColor, text);

	g->AddText(font, fntSize, ImVec2(pos.x - offset, pos.y), outlineColor, text);
	g->AddText(font, fntSize, ImVec2(pos.x + offset, pos.y), outlineColor, text);

	g->AddText(font, fntSize, ImVec2(pos.x, pos.y - offset), outlineColor, text);
	g->AddText(font, fntSize, ImVec2(pos.x, pos.y + offset), outlineColor, text);

	g->AddText(font, fntSize, ImVec2(pos.x - offset, pos.y + offset), outlineColor, text);
	g->AddText(font, fntSize, ImVec2(pos.x + offset, pos.y - offset), outlineColor, text);

	g->AddText(font, fntSize, ImVec2(pos.x - offset, pos.y - offset), outlineColor, text);
	g->AddText(font, fntSize, ImVec2(pos.x + offset, pos.y + offset), outlineColor, text);

	g->AddText(font, fntSize, pos, color, text);
}