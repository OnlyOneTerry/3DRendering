# 3D插件使用说明

## windows下安装依赖

###  安装VCPKG

	本工程使用了vcpkg，先确保电脑中已经安装了vcpkg.

```` bash
	git clone https://github.com/Microsoft/vcpkg.git
	.\vcpkg\bootstrap-vcpkg.bat
````

### 配置VCPKG

	添加环境变量，名称：VCPKG_BASE_DIR，值：为vcpkg的根目录，如c:\opt\vcpkg

### VCPKG安装依赖
      
```` bash
	vcpkg install glfw3:x64-windows
	vcpkg install glm:x64-windows
	vcpkg install tinyxml:x64-windows
  vcpkg install assimp:x64-windows
  vcpkg install egl-registry:x64-windows
  vcpkg install log4cplus:x64-windows
  vcpkg install freetype:x64-windows
  
````

### 其他依赖



## Ubuntu下配置

### 安装glm

```sh
sudo apt-get install libglm-dev
```

若安装不成功或者之后的所有库成功安装后因为glm的问题cmake不成功，可以尝试下面的方法：

下载链接：https://github.com/g-truc/glm

解压，进入文件夹，输入以下命令

```sh
mkdir build && cd build
cmake ..
make
sudo make install
```

<u>可能出现的问题</u>：C++版本问题，在make的时候会提示，出现的话可以在glm/CMakeLists.txt中添加

```cmake
set(CMAKE_CXX_STANDARD 11)
```

再重新cmake



### 安装glfw3

```sh
sudo apt-get install libglfw3-dev
```

### glad配置

下载链接：https://glad.dav1d.de/

api选择3.3，profile选择core(核心模式) , option选择“local files”，剩下的默认，然后点击generate

解压文件之后会出现include和src两个文件夹

```sh
sudo mv glad /usr/include

sudo mv KHR /usr/include
```



### 安装assimp

```sh
sudo apt-get install libassimp-dev
```

### 安装egl

```sh
sudo apt-get install libgles2-mesa

sudo apt-get install libgles2-mesa-dev 
```

### 安装log4cplus

```sh
sudo apt-get install liblog4cplus-dev
```

### 安装tinyxml

```sh
sudo apt-get install libtinyxml-dev
```

配置安装之后正常进入cmake

