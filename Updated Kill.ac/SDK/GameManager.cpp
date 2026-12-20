#include "pch.h"

List<Poolable*>* PrefabPool::GetStack()
{
	if (!Memory::IsValidCheck(this))
		return {};

	static uintptr_t var = 0x402402;

	if (var == 0x402402)
	{
		var = il2cpp::offset(_("%60ef65dac0e537007b8e0d58170d9843e3b6c026"), _("%f686d05bdf5f9397da47ea640f0433ddabe99d49"));
	}

	return MemcpyRef<List<Poolable*>*>{reinterpret_cast<UINT_PTR>(this) + var};
	//return *reinterpret_cast<List<Poolable*>**>(this + 0x28);
	//public Stack<Poolable> %
	//ILField(List<Poolable*>*, "%e06d4db4eee90477ededa904d53aa600ae0ca74b", "%a20691b987f3727a7789b9ad1b7daed985cd2b82", "");

	//0x28
}

c_dictionary<uint32_t, PrefabPool*>* PrefabPoolCollection::GetStorage()
{
	if (!Memory::IsValidCheck(this))
		return {};

	return Memory::read<c_dictionary<uint32_t, PrefabPool*>*>(this + 0x10);
}

GameManager* GameManager::GetGameManager()
{
	return nullptr;
	/*uintptr_t klass = Memory::read<uintptr_t>(m_game_assembly + Offsets::GameManager::GameManager_C);
	if (!Memory::IsValidCheck(klass))
		return {};

	uintptr_t statik = Memory::read<uintptr_t>(klass + Offsets::BaseNetworkable::staticFields);
	if (!Memory::IsValidCheck(statik))
		return {};

	uintptr_t gm_Instance = Memory::read<uintptr_t>(statik + Offsets::GameManager::GameManagerInstance);
	if (!Memory::IsValidCheck(gm_Instance))
		return {};

	return reinterpret_cast<GameManager*>(gm_Instance);*/
}

PrefabPoolCollection* GameManager::GetPool()
{
	if (!Memory::IsValidCheck(this))
		return {};

	return Memory::read<PrefabPoolCollection*>(this + Offsets::GameManager::Pool);
}

