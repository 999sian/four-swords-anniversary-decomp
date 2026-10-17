// rom: 0x0208be04 _ZN11DataManager9loadGroupEPiS0_
// rom: 0x0208be58 _ZN11DataManager12loadSequenceEPiS0_
extern "C" void __msl_assertion_failed(const char* expr, const char* file, const char* func, int line);
struct SndArc;
void SndArc_activate(SndArc*);
struct DataManager { SndArc* archive; void loadGroup(int* out, int* in); void loadSequence(int* out, int* in); };
extern "C" void func_020c0c28(int* out, int in);
extern "C" void func_020c0c40(int* out, int in);
// The function-name strings sit outside this unit's carved .data range (0x0211AAF2 and
// 0x0211AAFC, src/data/w3_data_12.cpp); only the "archive" / "DataManager.cpp" literals are ours.
extern "C" const char s_func_loadGroup[];
extern "C" const char s_func_loadSequence[];
void DataManager::loadGroup(int* out, int* in) {
    if (!archive) __msl_assertion_failed("archive", "DataManager.cpp", s_func_loadGroup, 43);
    SndArc_activate(archive);
    func_020c0c28(out, *in);
}
void DataManager::loadSequence(int* out, int* in) {
    if (!archive) __msl_assertion_failed("archive", "DataManager.cpp", s_func_loadSequence, 50);
    SndArc_activate(archive);
    func_020c0c40(out, *in);
}
