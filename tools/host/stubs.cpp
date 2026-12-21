#include "types.h"
using melonDS::u32;
namespace MelonDSAndroid { bool areRenderer2DDebugControlsActive(){return false;} bool areRenderer2DDebugObjectsEnabled(u32){return true;} bool areRendererDebugBgObjLogsEnabled(){return false;} bool areRendererDebugToolsEnabled(){return false;} int getRenderer2DDebugForcedMode(u32){return -1;}
bool isRenderer2DDebugBackgroundKindEnabled(u32){return true;} bool isRenderer2DDebugBgLayerEnabled(u32,u32){return true;} bool isRenderer2DDebugBgPriorityEnabled(u32,u32){return true;} bool isRenderer2DDebugObjectFeatureEnabled(u32){return true;} bool isRenderer2DDebugObjectOrderEnabled(u32,u32){return true;} bool isRenderer2DDebugObjectPriorityEnabled(u32,u32){return true;} bool isVulkanGpu2DPerfLoggingEnabled(){return false;} }
