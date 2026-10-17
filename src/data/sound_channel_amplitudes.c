/* SND_CalcChannelVolume clamps tenths-of-a-decibel input to -723..0,
 * indexes these unsigned hardware amplitudes at db+723, and supplies its
 * divisor selector in the result's high byte. tools/gen_sound_channel_amplitudes.py uses
 * nearest_integer(128*10^(db/200)*divisor), capped at 127, with divisors
 * 16/4/2/1 for db<-240/<-120/<-60/otherwise. Original entries at -121,-61,-1
 * use 126 rather than 127; preserve those three endpoint lookup values.
 * The following four-byte value 188 is outside the indexed object. */
#define gSoundChannelAmplitudeByDecibel data_020cd380
/* semantic-data: 724 decibel-indexed hardware volume amplitudes. */
unsigned char gSoundChannelAmplitudeByDecibel[724] = {
#include "generated/sound_channel_amplitudes.inc"
};
