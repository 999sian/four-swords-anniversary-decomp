// Camera setup shared by the final transition state.
static inline void StateMachineSetCamera(const u32& mask, Cam* camera, const u8& counter)
{
    camera->objptr = mask;
    ((volatile Cam*)camera)->counterHi = counter;
}
static inline void StateMachineSetObject(Cam* const& camera, u32 value)
{
    camera->objptr = value;
}
