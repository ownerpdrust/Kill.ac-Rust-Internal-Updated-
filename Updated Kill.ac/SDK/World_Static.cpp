#include "pch.h"

int World_Static::get_Size()
{
   /* uintptr_t kl = il2cpp::FindClass(_("%4b013295a2876bc8642b0b594441da7db0f26a7c.%a50f7e7b4b4af4ad0a068adba22a21e32bf1c912"), _(""));
    if (!Memory::IsValidCheck(kl))
        return 0;*/
    uintptr_t world = Memory::read<uintptr_t>(m_game_assembly + Offsets::World::World_C);



    uintptr_t static_fields = Memory::read<uintptr_t>(world + Offsets::Field::World_Static_staticFields);
    if (!Memory::IsValidCheck(static_fields))
        return 0;

    return Memory::read<int>(static_fields + Offsets::Field::World_Static__size);
}

