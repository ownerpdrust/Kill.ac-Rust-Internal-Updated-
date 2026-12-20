#include "pch.h"
class ItemContainerSource
{
public:
};


class ItemIcon
{
public:
	OFFSET_FIELD2("ItemIcon", "containerSource", "", containerSource, ItemContainerSource*);
	//OFFSET_FIELD2("ItemIcon", "%46de38b3e28d09520a4d8f3a43b295b4ec802377", "", item, Item*);
	OFFSET_FIELD(Offsets::ItemIcon::Item, item, Item*);

	//temContainerSource* containerSource();

	void RunTimedAction();
};

void ItemIcon::RunTimedAction()
{
	using FunctionPointer = void(*)(ItemIcon*);
	static auto functionPointer = reinterpret_cast<FunctionPointer>((m_game_assembly + Offsets::Field::ItemIcon_RunTimedAction));
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	return detail::g_uwd_caller->call<void>(&func_info, this);
}

void Hooks::TryToMove(uintptr_t _This, bool fromMouse)
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake();
	TidMap_Enter(&GTidMap, CurrentThreadId);
#endif
	CallOriginalSafe(void, TryToMove, _This, fromMouse);


	if (Settings::Local::InstantLoot)
	{
		if (reinterpret_cast<ItemIcon*>(_This)->get_containerSource() && reinterpret_cast<ItemIcon*>(_This)->get_item())
		{
			reinterpret_cast<ItemIcon*>(_This)->RunTimedAction();
		}
	}

#ifndef DEBUG
	TidMap_Leave(&GTidMap, CurrentThreadId);
#endif
}