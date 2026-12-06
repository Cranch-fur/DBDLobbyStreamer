#pragma once
#include "Utilities.h"






class LobbyStreamer
{
private:
	static inline const SDK::FString customLobbyLevelName = L"LobbyCustom";

	static inline SDK::FName customLobbyLevelFName = SDK::FName();
	static inline SDK::ULevel* processedPersistentLevel = nullptr;

	static void StreamCustomLobby();
	static DWORD WINAPI ThreadSafeWorker();


public:
	static void Init();
};

