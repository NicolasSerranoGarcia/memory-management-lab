//TL;DR
// 4 big families of types in the standard: reference types, function types, void type and the rest (object types).
// is_object*, is_function*, is_void*, is_reference* checks if the type is part of each family
//an object in the standard must be an object type, but not every object type implies on an object creation.
//Ej:
struct foo{
    unsigned int g : 4;
};

//foo.g is not an object (it's not addressable), but:

static_assert(std::is_object_v<unsigned int>);

//it's declared type is of type object.

//an object must have a type, a size, be addressable, have alignment and a duration (once it's lifetime has started)

#include <type_traits>
#include <iostream>

struct bits{
    int a: 4;
};

class empty{};

void foo(){}

// c++ defines objects, not in an OOP fashion, but rather as region in memory
//that has a type, duration (lifetime determined by the storage type), alignment and size (at least 1 byte, where 1 byte
//is implementation defined, and can correspond with the notion of byte (8 bits) or can be more, depending on the arch).
//It is important to note that a byte is the minimum addressable unit of the standard. If a byte is defined as a contiguous
//region of 16 bits, the minimum addressable unit (in practice for that env) is 2 "real" bytes of the system, because
//the rules of the standard don't allow for lower access. Remark that an object must occupy at least 1 byte, with this definition
//of byte. 
int main(){ 
    static_assert(std::is_object_v<int>);
    static_assert(std::is_object_v<bool>);
    static_assert(std::is_object_v<bits>);
    static_assert(std::is_object_v<empty>);
    static_assert(!std::is_object_v<int&>);
    static_assert(std::is_function_v<decltype(foo)>);
    static_assert(std::is_reference_v<int&>);
    static_assert(std::is_reference_v<int&&>);
    static_assert(!std::is_object_v<void>);
    static_assert(std::is_void_v<void>);
    //decltype 
    //static_assert(std::is_object_v<decltype(main)>);
    //static_assert(std::is_object_v<decltype(foo)>);
}

//in short, an object can be identified as a memory region that has a type, has a duration once it's lifetime has started
//has a size and has alignment

//there are 4 families of types in the standard: void, function types, reference types and the rest (object types). 
//All objects have a type that corresponds to the object types family, but not all object types imply that there exists
//an object of that type


//is_object* asks if it is an object type, not an object itself
//is_function* asks if the type is of function type
//is_reference* asks if the type is of reference type
//is_void* asks if the type is of void type

