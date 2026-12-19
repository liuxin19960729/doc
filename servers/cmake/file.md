# file
```
该命令用于访问文件系统的文件和路径操作




note:

file(RELATIVE_PATH)
file(TO_CMAKE_PATH) 
file(TO_NATIVE_PATH) 

已经被
cmake_path(RELATIVE_PATH)
cmake_path(CONVERT ... TO_CMAKE_PATH_LIST) 
cmake_path(CONVERT ... TO_NATIVE_PATH_LIST)

取代



```

## file(GLOB)
```
file(GLOB <variable> )
生成与之匹配的文件列表 并且存储到 variable 中


v3.12
file(CONFIGURE_DEPENDS  <variable> )


# source_files 存储的是.cpp 结尾的源代码列表
file(GLOB source_files "${source_dir}/*.cpp")


```