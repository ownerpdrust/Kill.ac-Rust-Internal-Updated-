#pragma once
template < typename key_t, typename value_t = uintptr_t >
class c_dictionary {
public:
	inline int count() {
		if (!this)
			return 0;

		return Memory::read< int >(this + 0x40);
	}

	inline uintptr_t entries() {
		if (!this)
			return { };

		return Memory::read< uintptr_t >(this + 0x18);
	}

	inline key_t key(int index) {
		if (!this)
			return { };

		return Memory::read< key_t >(this->entries() + 0x28 + static_cast<unsigned long long>(index) * 0x18);
	}

	inline value_t value(int index) {
		if (!this)
			return { };

		return Memory::read< value_t >(this->entries() + 0x30 + static_cast<unsigned long long>(index) * 0x18);
	}
};

template<typename T = void*>
class List {
public:
	T GetBuffer() {
		return Memory::read<T>((uintptr_t)this + 0x10);
	}

	T GetArray(int index) {
		return Memory::read<T>((uintptr_t)this->GetBuffer() + (0x20 + ((uintptr_t)index * 0x8)));
	}

	int GetSize() {
		return Memory::read<int>((uintptr_t)this + 0x18);
	}
};
class Poolable : public Component {
public:

};

class PrefabPool {
public:
	List<Poolable*>* GetStack(); //0x28
};

class PrefabPoolCollection {
public:
	c_dictionary<uint32_t, PrefabPool*>* GetStorage();
};

class GameManager {
public:
	static GameManager* GetGameManager();


	PrefabPoolCollection* GetPool();
};
