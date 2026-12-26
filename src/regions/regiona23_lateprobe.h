// Probe: defines Msg_IdleLate right after Msg_Update (before Msg_PlayCursor), so it is a
// deferred inline of the caller. Experimental, not included by any file.
#ifndef REGIONA23_LATEPROBE_H
#define REGIONA23_LATEPROBE_H
// (Probe result: a deferred inline defined after Msg_Update is still dropped at IR under
// -ipa file, test and loads included. Nothing left here.)
#endif
