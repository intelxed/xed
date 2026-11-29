/* BEGIN_LEGAL 

Copyright (c) 2026 Intel Corporation

  Licensed under the Apache License, Version 2.0 (the "License");
  you may not use this file except in compliance with the License.
  You may obtain a copy of the License at

      http://www.apache.org/licenses/LICENSE-2.0

  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License.
  
END_LEGAL */
/// @file xed-common-hdrs.h
/// 



#ifndef XED_COMMON_HDRS_H
# define XED_COMMON_HDRS_H



#if defined(__FreeBSD__) || defined(__NetBSD__)
# define XED_BSD
#endif
#if defined(__linux__)
# define XED_LINUX
#endif
#if defined(_MSC_VER)
# define XED_WINDOWS
#endif
#if defined(__APPLE__)
# define XED_MAC
#endif

/* XED_HOST_NON_X86: defined only when the compiler target (the host that runs
   the compiled code) is a known non-x86 architecture, to exclude host x86
   instructions (e.g. CPUID, RDTSC). */
#if (defined(__i386__) || defined(__x86_64__) || \
     defined(_M_IX86) || defined(_M_X64)) && \
    !defined(_M_ARM64EC) && !defined(__arm64ec__)
   /* x86 target */
#elif defined(__aarch64__) || defined(_M_ARM64) || \
      defined(_M_ARM64EC) || defined(__arm64ec__) || \
      defined(__arm__) || defined(_M_ARM) || \
      defined(__riscv) || defined(__loongarch__) || \
      defined(__powerpc__) || defined(__powerpc64__) || defined(__ppc__) || \
      defined(__mips__) || defined(__s390__) || defined(__sparc__) || \
      defined(__ia64__) || defined(_M_IA64) || defined(__wasm__) || \
      defined(__alpha__) || defined(__m68k__) || defined(__hppa__)
# define XED_HOST_NON_X86
#endif


#if defined(XED_DLL)
//  __declspec(dllexport) works with GNU GCC or MS compilers, but not ICC
//  on linux

#  if defined(XED_WINDOWS)
#     define XED_DLL_EXPORT __declspec(dllexport)
#     define XED_DLL_IMPORT __declspec(dllimport)
#  elif defined(XED_LINUX)  || defined(XED_BSD) || defined(XED_MAC)
#     define XED_DLL_EXPORT __attribute__((visibility("default")))
#     define XED_DLL_IMPORT
#  else
#     define XED_DLL_EXPORT
#     define XED_DLL_IMPORT
#  endif
    
#else
# define XED_DLL_EXPORT 
# define XED_DLL_IMPORT
#endif
    
#endif

