#include <iostream>
#include <type_traits>
#include <functional>

#define DDEBUG
#ifdef DDEBUG

#define LOG(err) std::cout << __func__; \
    std::cout << __LINE__; std::cout << err << std::endl;
#define ERR_ARGUMENT(err) throw \
    std::invalid_argument(err)
#define DUAL_ERROR_STATS(log) LOG(log) \
    ERR_ARGUMENT(log)
#define ARGS_EXPR(__argument__, err) \
    std::cout << __argument__ << "\n"; DUAL_ERROR_STATS(err)
#define ASSERT_ASSERT(args_expr, error_handle) ARGS_EXPR(args_expr, error_handle) 
#define ASSERT_ASSERT_(Type_name, args_expr) std::cout << args_expr; \
    if (!std::is_integral<Type_name>()) { ASSERT_ASSERT (args_expr, "error[type_name -> correct use: integral argument]");}
        
template<class TypeExpr>
int assert(TypeExpr x){
    ASSERT_ASSERT_(TypeExpr, x);
    return x;
}

void AssertErrCustom(double &args_expr, std::string &&error_handle){
    ASSERT_ASSERT(args_expr, error_handle);
}
#endif

int main(){
    assert(1);
    return 0;
}