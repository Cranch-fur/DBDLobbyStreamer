#include "LobbyStreamer.h"






void LobbyStreamer::StreamCustomLobby()
{
	if (SDK::UWorld* world = SDK::UWorld::GetWorld())
	{
		if ((world->PersistentLevel != processedPersistentLevel) && Utilities::Game::IsInMenuOrLobby(world))
		{
			printf("[DBDLobbyStreamer] Attempting GetStreamingLevel()\n");
			if (SDK::ULevelStreaming* levelStreaming = SDK::UGameplayStatics::GetStreamingLevel(world, customLobbyLevelFName))
			{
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
		}
	}
}

DWORD WINAPI LobbyStreamer::ThreadSafeWorker()
{
	printf("[DBDLobbyStreamer] ThreadSafeWorker() is now entering the loop\n");

	while (true)
	{
		EXCEPTION_POINTERS* exceptionInfo = nullptr;

		__try
		{
			StreamCustomLobby();
			Sleep(100);
		}
		__except (exceptionInfo = GetExceptionInformation(), EXCEPTION_EXECUTE_HANDLER)
		{
			if (exceptionInfo)
			{
				void* crashAddress = exceptionInfo->ExceptionRecord->ExceptionAddress;
				DWORD exceptionCode = exceptionInfo->ExceptionRecord->ExceptionCode;

				HMODULE hModule = GetModuleHandle(nullptr);
				uintptr_t baseAddress = (uintptr_t)hModule;
				uintptr_t relativeOffset = (uintptr_t)crashAddress - baseAddress;

				printf("[DBDLobbyStreamer] FATAL ERROR / CRASH in %s\n", __FUNCSIG__);
				printf("[DBDLobbyStreamer] Exception Code:   0x%08X\n", exceptionCode);
				printf("[DBDLobbyStreamer] Absolute Address: 0x%llX\n", (unsigned long long)crashAddress);
				printf("[DBDLobbyStreamer] Module Base:      0x%llX\n", (unsigned long long)baseAddress);
				printf("[DBDLobbyStreamer] Relative Offset:  0x%llX\n", (unsigned long long)relativeOffset);
			}

			processedPersistentLevel = nullptr;
			printf("[DBDLobbyStreamer] Restarting loop in 3 seconds...\n");
			Sleep(3000);
		}
	}

	return 0;
}




void LobbyStreamer::Init()
{
	printf("[DBDLobbyStreamer] Starting initialization sequence...\n");
	while (Utilities::Game::IsInitialized() == false)
	{
		Sleep(10);
	}

	printf("[DBDLobbyStreamer] Game is initialized, converting customLobbyLevelName (FString -> FName)\n");
	customLobbyLevelFName = SDK::UKismetStringLibrary::Conv_StringToName(customLobbyLevelName);

	printf("[DBDLobbyStreamer] Starting ThreadSafeWorker()...\n");
	CreateThread(0, 0, (LPTHREAD_START_ROUTINE)ThreadSafeWorker, 0, 0, 0);
}