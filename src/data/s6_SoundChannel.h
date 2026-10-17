#pragma once
// PCM sound voice wrapper (vtable 0x0211b080, base vtable 0x0211ab64 owned by another slice; ctor 0x0208beac, dtor body 0x0208bee4).
// Instances are 32 bytes (array stride 0x20 at 0x02177494.., cf. 0x0208c554 loops over 2).
struct SndChan;  // SDK channel record (20-byte stride table; +0 = channel index, +4 = rate, +8 = active flag)
extern "C" {
    SndChan* SndAllocChannel(int type);                                          // 0x020bf4e4
    void     SndFreeChannel(SndChan*);                                           // 0x020bf528
    int      SndSetupChannel(SndChan*, int format, int data, int loop,           // 0x020bf540
                             int p0, int p1, int p2, int p3, int p4, int p5);
    void     SndStopChannel(SndChan*);                                           // 0x020bf66c
    void     SndSetChannelVol(SndChan*, int);                                    // 0x020bf6a8
    void     SndSetChannelArg(SndChan*, int);                                    // 0x020bf6d0
    int      SndIsChannelActive(SndChan*);                                       // 0x020bf6f4
    void     SndReleaseChannel(SndChan*);                                        // 0x020bf750
}
struct SndVoiceBase {  // Cls_0211ab5c
    virtual ~SndVoiceBase();          // vf00/vf01 (0x0208becc / 0x0208bed0)
    virtual bool isOpen();            // vf02 (0x0208bee8: return false)
    unsigned char pad4[6];
    unsigned short pos88;             // +10  (volume & 0xff) << 8
    unsigned char pad12[2];
    unsigned char vol8;               // +14
    unsigned char pad15[3];
    unsigned short pan88;             // +18  (pan & 0xff) << 8
    unsigned char pad20[2];
    unsigned char pan8;               // +22
    unsigned char pad23;
    SndVoiceBase();
};
struct SndVoice : SndVoiceBase {      // Cls_0211b078
    SndChan*       chan;      // +24 SDK channel (0 when closed)
    unsigned short volume;    // +28 last requested volume
    unsigned char  type;      // +30 channel type/index passed to SndAllocChannel
    unsigned char  muted;     // +31
    SndVoice();
    virtual bool isOpen();                       // vf02 0x02090550; declared first: the key function (vtable here)
    virtual ~SndVoice();                         // C2/D1/D0 use typed C ABI entries in the .cpp; retain only the ROM variants
    virtual void setVolume(unsigned short v);    // vf03 0x02090634
    virtual void setArg(int v);                  // vf04 0x02090674
    virtual void stop();                         // vf05 0x020906a4
    virtual void setMute(int m);                 // vf06 0x020906cc
    void setType(unsigned char t);               // 0x02090510
    void close();                                // 0x02090518
    int  open(int format, int data, int loop, int p0, int p1, int p2, int p3, int p4, int p5);  // 0x02090578
};
