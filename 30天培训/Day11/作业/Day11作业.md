## Day11作业

### 问题1

> 20ms 周期、1.5ms 高电平对应的占空比。

$$
D=\frac{t_{高}}{T}\times 100\%=\frac{1.5\mathrm{ms}}{20\mathrm{ms}}\times100\%=7.5\%
$$

### 问题2

> 计算实现舵机所需的 PSC/ARR 值。

我们取`PSC=71`，那么
$$
T=\frac{(PSC+1)(ARR+1)}{f_{TIM}}\Rightarrow 20\mathrm{ms}=\frac{(71+1)\times(ARR+1)}{72MHz}\Rightarrow ARR=19999
$$
此时，
$$
\mathrm{Duty}=\frac{CRR}{ARR+1}\Rightarrow \mathrm{CRR}=1500
$$


### 问题3

> 背记舵机 PWM 参数范围（0.5~2.5ms）。

SG90舵机输入PWM信号要求：周期为20ms，高电平宽度0.5~2.5ms

| 脉冲宽度             | 舵机输出轴转角      |
| ---------------- | ------------ |
| $0.5\mathrm{ms}$ | $-90\degree$ |
| $1\mathrm{ms}$   | $-45\degree$ |
| $1.5\mathrm{ms}$ | $0\degree$   |
| $2\mathrm{ms}$   | $+45\degree$ |
| $2.5\mathrm{ms}$ | $+90\degree$ |
