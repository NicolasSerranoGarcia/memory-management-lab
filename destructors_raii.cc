//destructors are implicitly marked as noexcept, so throwing(directly or indirectly) from  destructor will call 
//std::terminate()
//If the destructor throws, it is probably because the constructor created an invalid state for the object, or the concept
//of the class itself is wrongly defined 


//unique_ptr generally has the same size as that of a raw pointer. It is just RAII with copy deleted

//unique ptrs have template speciallization for arrays, which allows, as with raw pointers, [] access, and 
// deletion with delete [] p;

//they behave as expected as that of a raw pointer