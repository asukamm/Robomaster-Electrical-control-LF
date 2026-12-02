# 达妙 DM-MC-Board01 V2 HAL2 实操

两次实验合用一个固件。板子上电后用户 LED 初始点亮；按用户键使灯熄灭；USART3 收到的字节原样回显，其中 ASCII `1` 点亮、`0` 熄灭。其他字节只回显，不改变灯。代码不运行厂家的综合功能自测，不调用电机、舵机、CAN 或加热应用。

## 构建

1. 取[达妙官方 GitHub 镜像的固定版本](https://github.com/dmBots/dm-mc01/tree/854636699bef5b1bf45aaa7fb8041cb3fefd3e93/V2/examples/C593_all/mc01_rc_all_cmake)，复制 `mc01_rc_all_cmake` 工程到另一个目录，保留厂商工程作为备份。
2. 用本目录的 `main.c` 替换副本根目录里的 `main.c`，并将 `homework_logic.c`、`homework_logic.h`、`homework.cmake` 复制到同一位置。不要复制 `test_logic.c`，它是电脑上单独运行的测试。
3. 从根 `CMakeLists.txt` 移除 `add_subdirectory(middleware/bmi08x)`、`add_subdirectory(board)`、`add_subdirectory(app)` 以及链接 `_board`、`_app` 的整个 `target_link_libraries` 块。在 `include(cmake/components.cmake)` 后加 `include(homework.cmake)`。这会移除有重名回调的 RS485 示例，仅保留生成代码依赖的 USB 支持文件，不启动 USB CDC 应用。按官方 README 准备 CMake ≥3.30、Ninja 和 GNU Arm 工具链（官方使用 GCC 14.3.1）。
4. 在工程副本根目录运行 `cmake --preset debug_GCC_STM32C593RGT6`，然后运行 `cmake --build --preset debug_GCC_STM32C593RGT6 --parallel`。固件位于 `build/debug_GCC_STM32C593RGT6/`。

电脑上可用 `cc -std=c11 -Wall -Wextra -Werror homework_logic.c test_logic.c -o test_logic` 单独测试消抖和命令识别。HAL2 和芯片启动配置来自厂商工程，不将第三方工程或群附件另行上传。

离线验证已通过：电脑端用例覆盖按键抖动、长按、重新按下、毫秒计数回绕及串口命令；Cortex-M33 目标已完整编译、链接并生成 HEX，并核对了 EXTI15、USART3 中断入口及 UART 接收回调确实链接进固件。这不等同于实板验收。

## 按键中断

`PA15` 由板上 R61 上拉，SW1 按下接地。内部上下拉保持关闭，按键触发选下降沿；`PC0` 用户 LED 为低电平点亮。中断回调只记录下降沿和时间；主循环依据毫秒计时确认低电平稳定 30 ms，再熄灯。按住只确认一次，松开稳定后才接受下一次按下；不会调用中断内延时。

| 实验动作 | 预期现象 | 现场结果 |
|---|---|---|
| 正常复位 | 用户 LED 初始亮 | 待烧录后观察 |
| 短按一次后松开 | 用户 LED 灭，松手不会亮 | 待观察 |
| 用串口点亮后，再长按 | 用户 LED 灭，不重复翻转 | 待观察 |
| 示波器单次捕获 PA15 | 可测按下边沿和机械抖动区间；30 ms 是软件设计值，不是实测值 | 群里通知暂缓 |

## 串口回显与控灯

采用硬件 USART3，115200、8-N-1，不开流控。HAL2 字节接收完成回调将数据放入队列并重新开始接收；主循环处理指令并回显。64 槽队列可存 63 字节；如果持续发送导致溢出，`rx_dropped` 记录溢出次数，本练习按单字符或短消息验证，不承诺满速持续传输。

据 V2 电气原理图，UART3 接口 `P13`：1 为板上 5 V、2 为 GND、3 为板上 RX、4 为板上 TX。使用 **3.3 V TTL 电平** USB 转串口模块：模块 TX 接板上 RX、模块 RX 接板上 TX、GND 共地。板用现有 USB 供电；**不要连接 P13 的 5 V 引脚，不接 RS‑232 或 RS‑485 信号**。按原理图和接口标记核对脚位，不按线色猜测。电脑目前识别的 `COM9` 是 USB CDC，不是这个硬件 UART；实验固件未调用 USB CDC 初始化。

关闭串口工具的本地回显和自动换行，发送 `1`、`0`、`OK`。预期分别收到相同字节，前两次由现场确认灯亮／灭，第三次灯维持原状。**未连接转串口模块，暂无现场回显记录。**

## 上板前

照片中的四芯 SWD 线没有接下载器。优先用适配的 SWD 下载器：只读识别芯片，确认现有固件可备份或有可靠恢复文件，征得同意后才烧录。不接电机、舵机或外部负载。STM32C59x 的系统 Bootloader 也支持 USB DFU，但正常 `COM9` 不是 DFU；目前未验证这块板的 DFU 进入条件，也不为实验改选项字节。

资料：[达妙 V2 工程和原理图](https://gitee.com/kit-miao/dm-mc01/tree/master/V2)；[ST AN2606，STM32C5A3xx/59xxx 系统 Bootloader](https://www.st.com/resource/en/application_note/an2606-stm32-microcontroller-system-memory-boot-mode-stmicroelectronics.pdf#page=90)。
