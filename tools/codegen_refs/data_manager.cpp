// rom: 0x0208be04 loadGroup      (DataManager.cpp line 43: literal-pool strings + assert + 2 calls)
// rom: 0x0208be58 loadSequence   (DataManager.cpp line 50)
void AssertFail(const char* expr, const char* file, const char* func, int line);
struct Archive;
int  Lookup(Archive*);
struct DataManager { Archive* archive; void loadGroup(int* out, int* in); void loadSequence(int* out, int* in); };
extern void Load43(int* out, int in);
extern void Load50(int* out, int in);
void DataManager::loadGroup(int* out, int* in) {
    if (!archive) AssertFail("archive", "DataManager.cpp", "loadGroup", 43);
    Lookup(archive);
    Load43(out, *in);
}
void DataManager::loadSequence(int* out, int* in) {
    if (!archive) AssertFail("archive", "DataManager.cpp", "loadSequence", 50);
    Lookup(archive);
    Load50(out, *in);
}
