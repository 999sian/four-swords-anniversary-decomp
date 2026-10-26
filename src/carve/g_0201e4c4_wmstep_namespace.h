#pragma once

struct DS;
namespace NitroWM {
extern "C" int WM_StepDataSharing(DS* ds, const void* sendData, void* receiveData);
}
