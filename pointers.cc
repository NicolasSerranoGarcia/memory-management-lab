//a pointer is a typed address
//it associates what there is in a memory location with a type
//unless it is uninitialized, is null, or it has artifically been made to point to another thing by the programmer, 
//the type is true to what there is in that memory address

int main(){
    char * p;
    
    p = 0; // same as nullptr, but doesn't necessarily point to 0x0, it's just a convention

    p = nullptr; 
}

//types carry semantics (how should something declared as it should behave).

// void* means “address with no specific (type-related) semantics.” A void* is an address
// with no associated type. All pointers (if we discount the const and volatile qualifiers)
// // are implicitly convertible to void*; an informal way to read this is as “all pointers, regardless
// of type, really are addresses.”

//char* is pointer to a byte, as a inheritance of C. It is not a pointer to a character.
//it is the same as std::byte* (since c++17)

//sizeof(char) <==> byte
//note that sizeof(char) could be bigger than 8 bits (recall byte definition in the standard)

#include <climits>
#include <bitset>
static_assert(CHAR_BIT >= 8);


bool same_bytes(const char *p0, const char *p1,
    std::size_t n) {
    for(std::size_t i = 0; i != n; ++i)
        if(*(p0 + i) != *(p1 + i))
            return false;
    return true;
}