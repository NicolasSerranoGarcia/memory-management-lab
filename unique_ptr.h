#include <type_traits>

template<typename T>
struct default_deleter{
    void operator()(T* p){ delete p; };
};

template<typename T>
struct default_deleter<T[]>{
    void operator()(T* p){ delete [] p; };
};

template<typename T>
struct function_deleter_wrapper{
    void (*pf)(T*);

    function_deleter_wrapper(T* t) : pf{t}{};
    void operator()(T* t){ pf(t); };
};



template <class T>
struct is_deleter_function_candidate
: std::false_type {};

template <class T>
struct is_deleter_function_candidate<void (*)(T*)>
: std::true_type {};

template <class T>
constexpr auto is_deleter_function_candidate_v =
is_deleter_function_candidate<T>::value;



template<typename T, typename D = default_deleter<T>>
class unique_ptr : std::conditional_t<is_deleter_function_candidate_v<D>, function_deleter_wrapper<T>, D>{
    using deleter_type = std::conditional_t<is_deleter_function_candidate_v<D>, function_deleter_wrapper<T>, D>;

    T* ptr_ = nullptr;
    public:
        unique_ptr() noexcept = default;

        unique_ptr(T* ptr) : ptr_(ptr){};

};