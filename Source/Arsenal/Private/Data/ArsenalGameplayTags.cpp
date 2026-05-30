// MIT


#include "Data/ArsenalGameplayTags.h"
#include "NativeGameplayTags.h"

namespace ArsenalGameplayTags
{
	namespace DataRetrievalMode
	{
		UE_DEFINE_GAMEPLAY_TAG(TAG_Arsenal_DataRetrievalMode_DataTable, TEXT("Arsenal.DataRetrievalMode.DataTable"))
		UE_DEFINE_GAMEPLAY_TAG(TAG_Arsenal_DataRetrievalMode_API, TEXT("Arsenal.DataRetrievalMode.API"))
	}
	namespace InventorySceneCapture
	{
		namespace AttachmentMode
		{
			UE_DEFINE_GAMEPLAY_TAG(Transform, TEXT("Arsenal.InventorySceneCapture.Transform"))
			UE_DEFINE_GAMEPLAY_TAG(BoomArmComponent, TEXT("Arsenal.InventorySceneCapture.BoomArmComponent"))
		}
	}
}
