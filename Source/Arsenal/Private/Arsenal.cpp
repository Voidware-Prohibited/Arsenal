// Copyright Epic Games, Inc. All Rights Reserved.

#include "Arsenal.h"
#include "Utility/ArsenalLog.h"

#if WITH_EDITOR
#include "MessageLogModule.h"
#endif

#define LOCTEXT_NAMESPACE "FArsenalModule"

void FArsenalModule::StartupModule()
{
	IModuleInterface::StartupModule();
	
#if WITH_EDITOR
	auto& MessageLog{FModuleManager::LoadModuleChecked<FMessageLogModule>(FName{TEXTVIEW("MessageLog")})};

	FMessageLogInitializationOptions MessageLogOptions;
	MessageLogOptions.bShowFilters = true;
	MessageLogOptions.bAllowClear = true;
	MessageLogOptions.bDiscardDuplicates = true;

	MessageLog.RegisterLogListing(ArsenalLog::MessageLogName, LOCTEXT("MessageLogLabel", "Arsenal"), MessageLogOptions);
#endif
}

void FArsenalModule::ShutdownModule()
{
	IModuleInterface::ShutdownModule();
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FArsenalModule, Arsenal)