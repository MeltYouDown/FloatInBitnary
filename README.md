# FloatInBitnary · 查看 float 的二进制表示

> 输入一个浮点数，输出它在内存里的 32 位 IEEE-754 编码（十六进制）。

## 简介

一个十几行的 C 小程序，用来直观地看「`float` 到底是怎么存的」：
把 `float` 变量的地址强制转换成 `int *` 再解引用，得到它四个字节按位解释成整数后的值，
用 `%X` 打印出来，就是 IEEE-754 单精度浮点数的十六进制位模式。

```c
float f;
scanf("%f", &f);
printf("%X", *(int *)&f);
```

## 如何运行

```bash
gcc main.c -o main
echo 12.5 | ./main
```

```bat
:: Windows (MinGW)
gcc main.c -o main.exe
echo 12.5 | main.exe
```

运行结果：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `12.5` | `41480000` | 符号 0，指数域 `0x82`(=130，实际指数 3)，尾数域 `0x480000` |
| `1.0` | `3F800000` | 经典的 1.0f 位模式 |
| `-2.0` | `C0000000` | 符号位为 1 |

## 项目结构

```text
FloatInBitnary/
├── main.c     # 全部代码
└── README.md
```

## 已知问题（保留原样，属于学习用的小程序）

- `*(int *)&f` 是**严格别名（strict aliasing）违规**，开了高等级优化时编译器可以假设二者不重叠，
  结果理论上不可靠；C99 以后应改用 `memcpy(&i, &f, sizeof i)` 或 `union { float f; unsigned u; }`
- 用 `int` 而不是 `unsigned int` 接收位模式，符号位为 1 时（如 `-2.0`）在部分实现上会打印成非法值，
  且 `%X` 不带补零，个别数值会少打印前导 0，稳妥写法是 `printf("%08X", u)`
- 依赖「`int` 4 字节、`float` 是 IEEE-754 单精度」，在小端机器上直接打印符合直觉
- 只处理 32 位 `float`，`double` 需要 64 位版本
- 仓库名 `FloatInBitnary` 是 `Binary` 的笔误，为保持链接稳定未改名

## 相关链接

- GitHub 仓库：<https://github.com/MeltYouDown/FloatInBitnary>

## 许可证

本项目使用 [MIT 许可证](./LICENSE)。
