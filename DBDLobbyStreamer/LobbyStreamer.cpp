#include "LobbyStreamer.h"






/* Runs on the game thread. */
void LobbyStreamer::StreamCustomLobby()
{
	SDK::UWorld* world = SDK::UWorld::GetWorld();
	if (world == nullptr)
		return;

	/* Outside the lobby the level is forgotten, so a new lobby level at the same address is streamed again. */
	if (Utilities::Game::IsInMenuOrLobby(world) == false)
	{
		processedPersistentLevel = nullptr;
		attemptedPersistentLevel = nullptr;
		return;
	}

	if (world->PersistentLevel == processedPersistentLevel)
		return;

	if (hasCustomLobbyLevelFName == false)
	{
		customLobbyLevelFName = SDK::UKismetStringLibrary::Conv_StringToName(customLobbyLevelName);
		hasCustomLobbyLevelFName = true;
	}

	/* Logged once per lobby, the streaming level can take a few updates to appear. */
	if (world->PersistentLevel != attemptedPersistentLevel)
	{
		printf("[DBDLobbyStreamer] Attempting GetStreamingLevel()\n");
		attemptedPersistentLevel = world->PersistentLevel;
	}

	SDK::ULevelStreaming* levelStreaming = SDK::UGameplayStatics::GetStreamingLevel(world, customLobbyLevelFName);
	if (levelStreaming == nullptr)
		return;

	if (levelStreaming->IsLevelLoaded() == false)
	{
		levelStreaming->SetShouldBeLoaded(true);
		printf("[DBDLobbyStreamer] levelStreaming->SetShouldBeLoaded(true)\n");
	}

	if (levelStreaming->IsLevelVisible() == false)
	{
		levelStreaming->SetShouldBeVisible(true);
		printf("[DBDLobbyStreamer] levelStreaming->SetShouldBeVisible(true)\n");
	}

	processedPersistentLevel = world->PersistentLevel;
	printf("[DBDLobbyStreamer] processedPersistentLevel = %s\n", processedPersistentLevel->GetFullName().c_str());
}




void LobbyStreamer::Init()
{
	printf("[DBDLobbyStreamer] Starting initialization sequence...\n");
	while (Utilities::Game::IsInitialized() == false)
	{
		Sleep(10);
	}

	printf("[DBDLobbyStreamer] Game is initialized, hooking the game thread...\n");
	if (GameThread::Install(StreamCustomLobby, updateIntervalMs) == false)
		printf("[DBDLobbyStreamer] Couldn't hook the game thread, the custom lobby won't be streamed\n");
}
