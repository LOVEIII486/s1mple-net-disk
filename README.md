# S1mpleNetDisk

## 介绍
一个Linux平台下使用C语言实现的简单网盘项目🥳🥳🥳

## 使用说明
### 服务端使用
- 在 `config/server.conf` 中修改ip和端口配置
- 确保你的 `server` 文件夹下有以下目录
  - `config` 配置文件
  - `include` 头文件
  - `log` 服务器日志
  - `obj` 编译过程生成的目标文件
  - `src` 源文件

### 客户端使用
- 确保你的 `client` 文件夹下有以下目录
  - `include` 头文件
  - `obj` 编译过程生成的目标文件
  - `src` 源文件
- 可用指令列表如下：
  - **ls**
  - **cd**
  - **pwd**
  - **remove**
  - **mv**
  - **mkdir**
  - **download**
  - **upload**


### Doxygen文档生成
- 使用了自定义主题 **doxygen-awesome-css**  
  🥰 https://github.com/jothepro/doxygen-awesome-css
- 生成引用关系图、函数调用关系图等需要额外安装 **graphviz**  
  ```shell
  sudo apt-get install doxygen graphviz
  ```
- 分别生成Client和Server的文档
  ```shell
  doxygen Doxyfile.client
  doxygen Doxyfile.client
  ```

## 项目模块划分

### 服务端模块

- [x] 网络通信
  - [x] 建立TCP/IP连接
  - [x] 单文件传输
  - [ ] 断线重连
  - [ ] 文件夹下载：递归添加？打包？

- [x] 线程池管理
  - [x] 线程池的创建、销毁
  - [x] 提交任务
  - [ ] 动态扩容策略？
  
- [x] 任务队列
  - [ ] 阻塞队列？

- [ ] 文件管理
  - [ ] 按用户分配不同的存储路径
  - [ ] 限制用户访问权限

- [x] 日志记录
  - [x] 日志接口函数定义
  - [x] 使用线程锁保证线程安全问题
  - [x] 日志文件切割与归档
  - [ ] 异步日志记录

- [ ] ...



### 客户端模块

- [x] 命令解析
  - [ ] help辅助命令
  - [x] 判断命令合法性

- [ ] 终端界面
  - [ ] 文件下载进度条（参考apt install）
  - [ ] 可以下载文件的同时输入新的指令？

- [x] 网络通信
  - [x] 与服务端建立TCP连接
  - [ ] 文件上传、下载

- [ ] 文件管理
  - [ ] 设置下载路径？

- [ ] ...
