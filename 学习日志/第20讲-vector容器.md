# 第 20 讲学习日志：vector 容器

- **对应作业**：[homework20](../课后作业/homework20)
- **本讲板块**：`std::vector`、范围 `for`、二维 vector、`std::sort`、扩容机制

## 一、知识板块

- 声明存放 100 个成绩的 `vector<double>`，用循环与 `max_element` 两种方式求最高分。
- `vector` 的 `size()` 是元素个数，`sizeof` 是整个对象的大小，两者含义不同；普通数组的 `sizeof` 能算出元素个数，而 `vector` 不能。
- 范围 `for`：用 `auto&` 才能修改元素，值传递只改副本。
- 用 `vector<Point>` 重写 `ArrayOfPoints`；用 `vector<vector<int>>` 实现 `rowSum`，支持不等长行。
- `vector<string>` 配合 `std::sort` 按字典序排序。
- `push_back` 与 `capacity`：容量不足时成倍扩容，`reserve` 可以预先分配避免多次搬移。

## 二、完成的任务

- 编写 7 个程序：成绩最高分、`size`/`sizeof` 对比、范围 `for` 乘 2、`vector<Point>`、二维 `rowSum`、姓名排序、容量增长观察。

## 三、收获与反思

- `vector` 自动管理内存、能动态增长，绝大多数场景应优先于裸动态数组。
- 扩容会搬移所有元素并使原有迭代器、指针、引用失效，已知规模时应先 `reserve`。
- 成倍扩容使 `push_back` 的均摊复杂度为 O(1)。

## 四、易错点与待巩固

- `for (auto x : v)` 无法修改容器元素。
- 对 `vector` 对象取 `sizeof` 得到的是对象头部大小，不是元素总字节数。
- 扩容后不要继续使用之前保存的指针或迭代器。
