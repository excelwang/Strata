# AIHOST T4 上的 Qwen4-35B-A3B

基于 Strata v0.2.44，提交 464a7bde8c67caf98a65a971fa8bc9856720941c。限定单卡 Tesla T4、SM75、q4_lite、Q8_0 投影、现有 FP16 激活和 INT8 KV，输入分块 1024。未经其他架构验证。仅更新引擎和启动参数，模型与服务接口不变。

## 构建

使用 Ubuntu 24.04、GCC 13、CMake、Ninja 和 CUDA 13.0.2 运行 bash /src/t4/build。源码挂载至 /src，CUDA 工具链在 /build/cuda，输出为 /build/t44/strata。部署时同时使用此程序和 t4/aihost.env。该文件供 docker run --env-file 读取。单独复制程序不会启用全部优化。

## 生效范围

* 预填充采用 64 波次专家调度，向量读取、低位解包、负载均衡、下投影与可直接写回的路由行合并。共享同一套内核主体。
* GDN 递推交错计算下一步点积，使用四头归一化。GDN 与 QSA 在不同层复用 64 MiB 权重缓存，共享专家另占 6 MiB。只对已核对尺寸的 Q8_0 权重走缓存路径。空间不足时回到原投影。
* QSA 对 8 个查询头使用紧凑矩阵布局。HC、归一化与 FP16 激活复用沿用本机已验证的组合。Q8 小批量解码使用四行处理。
* 沿用原 DFlash2 参数。实验性的动态宽度、双流调度、校验模式和计时开关都不在启动配置中。STRATA_T4_CHECK_GDN 和 STRATA_T4_CHECK_PROJECTIONS 只用于隔离测试，会重复执行计算。

## 回退

停止使用此配置，恢复之前的程序与环境，再验证模型加载、图片能力和上下文。仅移除 STRATA_T4_CACHE_QSA_SHARED 可退到 64 MiB 缓存。移除 STRATA_T4_CACHE_GDN 会关闭整个投影缓存。移除 STRATA_T4_GDN_PIPE 可恢复原递推。生产切换由 homelab 的 AIHOST 资源管理。

## 单行下投影的精度修订

在 SM75 的 Q8 预取分支中，当 T=1、RPW=1、N=2048、LR=256、HC=4 且工具链未默认锁定平方和顺序时，采用 gr_ssp4_locked(r, false)。先把 y² 舍入到 FP32，再用融合乘加累加 x²，与当前工具链的参考路径对齐。每线程至多一个四元组。保留快速预取，不变更权重、KV 精度和启动参数。此修订仅约束该处运算顺序，不保证所有序列与上游逐位一致。撤销本次修改可用 8f76b1971 重建。
