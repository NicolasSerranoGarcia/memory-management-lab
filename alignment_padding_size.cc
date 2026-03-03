//TL;DR
//alignof a struct/class == alignof widest member
//alignas can be used to ask for a specific alignment, and must be multiple of 2
//sizeof accounts for the padding in the object
//sizeof is multiple of alignof for every object
//all of them return bytes, in the standard sense

//all objects have a size
#include <iostream>
struct a{static int b;};

// int main(){
//     std::cout << sizeof(a) << std::endl;
//     // std::cout << std::addressof(a::b) << std::endl;
// }

struct empty{};

static_assert(sizeof(empty) > 0); //empty is usually 1

class X { };
class Y : X { // <--  private inheritance
    char c;
};

class s{
    char c;
    //default alignof(int) equals 4, which means that if an object of s is placed at byte 0, then c is at byte 1, and i must be at
    //a multiple of 4, (which means that the compiler will fill bytes 2 3 4 with padding, and place i from 4 to 8) 
    int i;
};

class s1{
    //here we don't have that problem, as whenever an instance of s1 is created, i will be placed first at a
    //multiple of 4 by default
    int i;
    alignas(int) char c;
};

class s3{
    //here we don't have that problem, as whenever an instance of s1 is created, i will be placed first at a
    //multiple of 4 by default
    int i;
    char c;
};

class s2{
    //here we don't have that problem, as whenever an instance of s1 is created, i will be placed first at a
    //multiple of 4 by default
    int i;
    short s;
    char c;
    char c1;
    char c2;
};

class A {
    short s;
    int n;
    char c;
};

int main() {
    static_assert(sizeof(Y) == sizeof(char)); // <-- here

    std::cout << sizeof(s) << std::endl; // 8
    std::cout << sizeof(s1) << std::endl; // probs 8 (if int is 4)
    std::cout << sizeof(s2) << std::endl;
    std::cout << sizeof(s3) << std::endl;

    alignas(8) int a = 3;

    std::cout << sizeof(A) << std::endl; //12
    std::cout << alignof(A) << std::endl; // 4
}

//an empty base subobject is not required to have additional space: EBO. The compiler skips the size of X, as it is empty
//and Y will already occupy at least 1 byte.
//Here X is not an independent object, but a subobject, and subobjects are not required to have the rules of objects

//ALIGNMENT

// The alignment of an object (or of its type) tells us where that object can be placed in memory. The
// char type has an alignment of 1, and as such one can place a char object literally anywhere (as long
// as one can access that memory). For an alignment of 2 (which is likely for type short), objects can
// only be placed at addresses that are a multiple of 2. More generally, if a type has an alignment of n,
// then objects of that type must be placed at an address that is a multiple of n.

