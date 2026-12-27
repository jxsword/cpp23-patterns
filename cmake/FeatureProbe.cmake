include(CheckCXXSourceCompiles)
set(_saved_flags "${CMAKE_REQUIRED_FLAGS}")
if(MSVC)
  set(CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS} /std:c++23")
else()
  set(CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS} -std=c++23")
endif()
check_cxx_source_compiles("
  #include <generator>
  std::generator<int> f(){ co_yield 1; }
  int main(){}" CPP23P_HAS_GENERATOR)
check_cxx_source_compiles("
  #include <flat_map>
  int main(){ std::flat_map<int,int> m; }" CPP23P_HAS_FLAT_MAP)
check_cxx_source_compiles("
  #include <mdspan>
  int main(){ int a[4]{}; std::mdspan<int,std::extents<size_t,2,2>> s(a); }" CPP23P_HAS_MDSPAN)
check_cxx_source_compiles("
  #include <expected>
  int main(){ std::expected<int,int> e{1}; (void)e; }" CPP23P_HAS_EXPECTED)
check_cxx_source_compiles("
  struct S{ template<class Self> void f(this Self&&){} };
  int main(){ S s; s.f(); }" CPP23P_HAS_DEDUCING_THIS)
set(CMAKE_REQUIRED_FLAGS "${_saved_flags}")
foreach(_p GENERATOR FLAT_MAP MDSPAN EXPECTED DEDUCING_THIS)
  if(NOT CPP23P_HAS_${_p})
    set(CPP23P_HAS_${_p} 0)
  endif()
endforeach()
message(STATUS "cpp23p probes: generator=${CPP23P_HAS_GENERATOR} flat_map=${CPP23P_HAS_FLAT_MAP} "
               "mdspan=${CPP23P_HAS_MDSPAN} expected=${CPP23P_HAS_EXPECTED} deducing_this=${CPP23P_HAS_DEDUCING_THIS}")
