P2P/ (项目根目录)
├── CMakeLists.txt                  # 【第一级】总控：定义项目属性、查找 Qt 库、进入子目录
├── resources/                      # 资源：图标、图片
│   └── icons/
├── savedata/                       # 默认接收目录
├── sentdata/                       # 默认发送测试目录
└── src/                            # 源代码主目录
    ├── CMakeLists.txt              # 【第二级】指挥：定义包含路径，管理各个子功能模块
    ├── main.cpp                    # 入口：负责启动各个模块
    ├── common/                     # 【常量区】不参与编译，仅存放头文件
    │   └── constants.h             # 记录端口、协议版本、UUID
    ├── core/                       # 【核心大脑】
    │   ├── CMakeLists.txt          # 【第三级】核心逻辑模块定义
    │   ├── devicediscovery.h/cpp   # UDP 发现
    │   ├── transfermanager.h/cpp   # 任务管理中心
    │   └── settings.h/cpp          # 配置保存
    ├── protocol/                   # 【协议语法】
    │   ├── CMakeLists.txt          # 【第三级】PIMP 协议模块定义
    │   ├── packet.h/cpp            # 封包/拆包
    │   └── bundle.h/cpp            # 传输包实体
    ├── network/                    # 【物理网口】
    │   ├── CMakeLists.txt          # 【第三级】基础连接模块定义
    │   ├── fileserver.h/cpp        # TCP 监听
    │   └── filesender.h/cpp        # TCP 连接
    └── gui/                        # 【视觉表现】
        ├── CMakeLists.txt          # 【第三级】界面模块定义
        ├── trayicon.h/cpp          # 托盘图标
        └── transferwindow.h/cpp    # 进度窗口