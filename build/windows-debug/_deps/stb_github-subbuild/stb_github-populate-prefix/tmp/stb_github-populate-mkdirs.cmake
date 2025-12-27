# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-src")
  file(MAKE_DIRECTORY "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-src")
endif()
file(MAKE_DIRECTORY
  "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-build"
  "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-subbuild/stb_github-populate-prefix"
  "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-subbuild/stb_github-populate-prefix/tmp"
  "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-subbuild/stb_github-populate-prefix/src/stb_github-populate-stamp"
  "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-subbuild/stb_github-populate-prefix/src"
  "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-subbuild/stb_github-populate-prefix/src/stb_github-populate-stamp"
)

set(configSubDirs Debug)
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-subbuild/stb_github-populate-prefix/src/stb_github-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/king 2024/Desktop/HW3/HW3/build/windows-debug/_deps/stb_github-subbuild/stb_github-populate-prefix/src/stb_github-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
