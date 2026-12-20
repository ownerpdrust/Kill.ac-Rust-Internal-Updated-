#pragma once
char* to_ansi(const wchar_t* unicode);

class Cache {
public:
	static void Init();
	static uintptr_t GetEntityList();
	static void ClearEntities();
	static const char* GetPlayerName(BasePlayer* player, bool isNpc);
	static const char* GetCorpseName(PlayerCorpse_o* corpse);
public:
	static inline std::vector<Player> players;
	static inline std::vector<OreResource> ores{};
	static inline std::vector<Collectible> collectibles{};
	static inline std::vector<Corpse> corpses{};
	static inline std::vector<Backpack> backpacks{};
	static inline std::vector<Base> bases{};
	static inline std::vector<OreResource> oreHotSpots{};
	static inline std::vector<OreResource> treeMarker{};
	static inline std::vector<RaidInfo>raids{};
	static inline std::vector<Vehicle>vehicles{};
	static inline std::vector<GameObject*> m_Raids;
	static inline std::vector<Item>items{};
public:
	static inline int PlayerCount;
	static inline int NPCCount;
	static inline ankerl::unordered_dense::map<uint64_t, const char*> steamPlayerNames{};
	static inline ankerl::unordered_dense::map<uint64_t, const char*> playerNames{};
	static inline montys::StringPoolParty stringPool{};
	static inline ankerl::unordered_dense::map<uint32_t, const char*> entityName{};
};

inline std::vector<BaseEntity*> m_Players;

struct ProcessedEffect {
	Vector3 position;
	EffectType type;

	bool operator==(const ProcessedEffect& other) const {
		return type == other.type && (position - other.position).length() < 0.01f;
	}
};

// Custom hash for unordered_set
struct ProcessedEffectHash {
	size_t operator()(const ProcessedEffect& key) const {
		return std::hash<int>()((int)key.type) ^ std::hash<int>()((int)(key.position.x * 1000)) ^
			std::hash<int>()((int)(key.position.y * 1000)) ^ std::hash<int>()((int)(key.position.z * 1000));
	}

};

inline std::unordered_set<ProcessedEffect, ProcessedEffectHash> processedEffects;