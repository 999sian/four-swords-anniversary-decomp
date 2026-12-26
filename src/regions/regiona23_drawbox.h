#ifndef REGIONA23_DRAWBOX_H
#define REGIONA23_DRAWBOX_H
// Msg_DrawBox takes u16 coordinates; the older int prototype in regiona23.cpp predates it.
namespace MsgBox {
extern "C" void Msg_DrawBox(u16 x0, u16 y0, u16 w, u16 h);
}
#endif
