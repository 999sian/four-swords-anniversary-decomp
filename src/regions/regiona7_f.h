// Camera setup shared by the final transition state.
static inline void StateMachineSetCamera(Cam* camera, const u32& mask, const u8& counter)
{
    camera->objptr = mask;
    ((volatile Cam*)camera)->counterHi = counter;
}
