# CEXCEL3

![example](./example/1.png)

## 介绍

大一写的不完善的东西，只有一些简单增删改查，年代久远，功能有哪些忘了

## 用法

- 用 VS Studio 启动
- Alt + 某个按键选择顶栏菜单
- 容易越界，先进开始，用 `Ctrl + ↑` 或 `Ctrl + ←`新建几行几列就能玩了

## 中文乱码问题

所有文件使用`UTF-8`编码，自行修改编码显示，对应代码：

```c
// CEXCEL.c/main()

// 关键：设置控制台输入/输出编码为UTF-8
SetConsoleCP(65001);   // 控制台输入编码（如scanf读取）
SetConsoleOutputCP(65001);  // 控制台输出编码（如printf打印）
```
