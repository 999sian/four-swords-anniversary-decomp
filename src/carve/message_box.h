#ifndef MESSAGE_BOX_H
#define MESSAGE_BOX_H

// The framed message box on the sub screen's BG0. MessageBox_Open is Node_Scroll, MessageBox_Close is
// func_020ac308. These name the members of data_0217e604 (ScrBox) and data_020de9f8 (ScrEntry) by meaning;
// a second struct laid over the same data would change the code mwcc makes.

#define g_messageBox      data_0217e604     // x, y, w, h: the box on the tilemap, for MessageBox_Close
#define box_savedFlag     data_0217e604.f4        // data_02117e60, which is 0 while the box is open
#define box_uploadTilemap data_0217e604.dirty     // the tilemap is a buffer in RAM, not VRAM
#define box_uploadTiles   data_0217e604.chrDirty  // the tiles are a buffer in RAM, not VRAM

// What to draw and how, 0x38 bytes: MsgBox in src/regions/s6_ent3.cpp, which has the flags' names.
#define box_text          data_0217e604.buf       // the start of it, as well as its tilemap
#define box_tiles         data_0217e604.chr
#define box_firstTile     data_0217e604.f58       // tile number and palette
#define box_frame         data_0217e604.f5a       // 1 = framed, frame style, palette in the high bits
#define box_align         data_0217e604.f5b       // 1 = centred across, 0x10 = centred down
#define box_lineGap       data_0217e604.f5e       // in tiles
#define box_colors        data_0217e604.f5f
#define box_maxWidth      data_0217e604.f63       // in pixels
#define box_textArg       data_0217e604.f6c       // handed to the text printer
#define box_messages      data_0217e604.f7c       // the message file
#define BOX_TEXT_SIZE     0x38

#define BOX_ENTRY_COLORS(id)   (data_020de9f8[id].mode >> 4)    // 0 orange, 1 blue, 2 green
#define BOX_ENTRY_MESSAGE(id)  data_020de9f8[id].anim
#define BOX_ENTRY_SOUND(id)    data_020de9f8[id].sound

#define G2S_GetBG0CharPtr   func_020133dc
#define G2S_GetBG0ScrPtr    func_02013144
#define MsgBox_CalcBounds   func_0204c3a4
#define MsgBox_Render       func_0204c4bc
#define MI_CpuFill8         func_02015c28

#endif
