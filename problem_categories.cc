//ill formed, no diagnostic required (IFNDR): This means that whatever it is being called on, is broken, and
//the compiler is in no need to tell you about it

//One Definition Rules (ODR): a thing can be declared multiple times, but defined only once in the same translation unit
//Undefined Behavior (UB): simply something that the standard lefts unspecified. Compilers can optimize based on the 
//assumption that our program has no UB 
//Implementation Defined Behavior: not really something bad, but something that is dependent on the platform (pragma, 
//number of bytes in an int...)
//Unspecified Behavior: non-documented, implementation-dependent (the state of a moved-from object, the order of
//evaluation in function calls that have calls to other functions, who does shared_mutex give priority to--if lock-shared()
//or lock()...)

//pointer convertible
//something is pointer convertible if the addresses coincide in a way that yu can cast one into another. For example:

#include <assert.h>
#include <type_traits>

struct S {
    int x;
    double y;
};

struct X{};

struct Y : X{};

int main(){
    //s and s.x are pointer convertible for a standard layout (alignment and offset)
    S s;

    static_assert(std::is_standard_layout_v<S>);

    assert(reinterpret_cast<void*>(&s) ==
    reinterpret_cast<void*>(&s.x));

    static_assert(std::is_standard_layout_v<X>);
    static_assert(std::is_standard_layout_v<Y>);

    //virtual and base classes are also pointer convertible
    Y y;
    X* x = &y;
}

//nullptr is not a pointer. It is an object that implicitly converts to a pointer:

void foo(){
    static_assert(!std::is_pointer_v<std::nullptr_t>); //generic: as it is really a pointer, fails
    static_assert(std::is_null_pointer_v<std::nullptr_t>); //specifically checks if it is nullptr
}