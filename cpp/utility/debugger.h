#include <iostream>

template<typename... Args>
void
dbg_out_impl(char const* const func,
	     char const* const file,
	     int const& line,
	     Args&&... args)
{
    std::cout << "func: " << func << " line" << ':' << line;
    ((std::cout << ' ' << args), ...) << '\n';
}

#ifdef ONPC
    #define dbg(...) dbg_out_impl(__func__, __FILE__, __LINE__, __VA_ARGS__)
#else
    #define dbg(...)
#endif
