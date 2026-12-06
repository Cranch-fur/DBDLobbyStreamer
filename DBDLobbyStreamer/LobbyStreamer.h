#pragma once
#include "Utilities.h"
#include "GameThread.h"






class LobbyStreamer
{
private:
	static inline const SDK::FString customLobbyLevelName = L"LobbyCustom";
	static inline const ULONGLONG updateIntervalMs = 100;

	static inline SDK::FName customLobbyLevelFName = SDK::FName();
	static inline bool hasCustomLobbyLevelFName = false;

	static inline SDK::ULevel* processedPersistentLevel = nullptr;
	static inline SDK::ULevel* attemptedPersistentLevel = nullptr;

	static void StreamCustomLobby();


public:
	static void Init();
};
