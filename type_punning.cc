//start_lifetime_as, char* unsigned char*, std::byte*, memcpy(), intptr_t, uintptr_t, common initial sequence...

//all of these concepts are used to subvert the system of types (raw manipulation, no semantics attached).
//They are different from casts, in the sense that they are a workaround that exits the standard way to work with memory.

//reinterpret_cast does not change the semantics of the thing you are trying to casts. It is a raw way of changing the type
//of something into another thing that may be unrelated.
//static cast may change the address interpretation of the thing you are trying to cast, in order to accomplish the semantics of 
//the destination type (for example in casts between inherited classes/structs)

//static_cast is evaluated at compile time, so there are no runtime guarantees if something goes wrong. 
//dynamic cast adds RTTI on the final binary for the types. It is mostly used by inheritance. 
//if it cannot cast the origin to the destination for polymorphism, it returns nullptr. If it is used for another purpose,
//it wil return std::bad_cast
//const_cast is used to remove cv_qualifiers from something that has vc_qualifiers, but with the stablished guarantee
//that the user of the cast must not use the returned non-cv-qualified construct as if it wasn't cv-qualified:
//think of a legacy codebase, where a function takes a non-cv-qualified param, but the function itself does not
//modify the parameter. If you want to pass a const value to this function, you can't, albeit you the semantics remain the same.
//this is a possible use case 