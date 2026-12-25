# java.io
## 包总结
```
1.FILE IO
2.Byte Stream
3.Character Stream
4.Buffered IO
5.基本数据类型读写
6.对象的序列化和反序列化
7.控制台输入输出
8.随机文件访问
```

## 核心概念
```
JavaIO 本质是对数据源和目的的抽象
1.内存,FILE,TCP ....数据读出
2.内存,FILE,TPC ...数据写入
```
## java.io 的整体架构
```java
1.字节流体系
处理原始字节数据

InputStream


2.FileInputStream  文件输入
  ByteArrayInputStram  内存输入

3.BufferedInputStream 缓冲输入
  DataInputStream 基本类型输入


OutPutStream
    字节输出抽象基类


FileOutputStream
ByteArrayOutputStream
BufferedOutputStream
DataOutputStream



2.字符流体系
用于处理字符数据，涉及字符编码和解码。

Reader

FileReader文件字符输入

StringReader 字符串输入

BufferedReader 缓冲字符输入

InputStreamReader 字节转字符

Writer

字符输出抽象基类

FileWriter 文件字符输出
StringWriter 字符串输出
BufferedWriter 缓冲字符输出
OutputStreamWriter 字符转字节



read()
    -1 表示已经读取文件末尾EOF
       note: 


字节和字符流相互转换

InputStram
InputStramReader 使用Charset 解码
Reader 读取字符

例如
try (Reader reader = new InputStreamReader(
        new FileInputStream("test.txt"),
        StandardCharsets.UTF_8)) {

    char[] chars = new char[1024];

    int len;

    while ((len = reader.read(chars)) != -1) {
        System.out.print(new String(chars, 0, len));
    }
}



Writer
OutputStreamWriter
OutPutStream




```

## 缓冲流
```java
BufferedInputStream
BufferedOutputStream

为什么需要缓冲

缓冲流通过在内存中维护缓冲去,减少底层I/O操作频率


java<---->  os 磁盘数据源

java<-----> buffer <-----> os 磁盘数据源


例如:
try (InputStream in = new BufferedInputStream(
        new FileInputStream("test.txt"))) {

    byte[] buffer = new byte[4096];

    int len;

    while ((len = in.read(buffer)) != -1) {
        // 处理数据
    }
}


```

## 字符流缓冲
```java
BufferedReader
BufferedWriter

try (BufferedReader reader =
         new BufferedReader(new FileReader("test.txt"))) {

    String line;

    while ((line = reader.readLine()) != null) {
        System.out.println(line);
    }
}


note:
    特别注意 readerLine()
    1.返回一行文本不包含结束符号
    2.遇到EOF 切灭有剩余字符返回null




BufferedWriter
    newLine() 用于写入对应平台的换行符

```

## 数据流
```java
DataInputStream
DataOutputStream

数据流用于以跨平台的二进制格式读写 Java 基本数据类型


- int
- long
- float
- double
- boolean
- char
- String（UTF 格式

例如:
try (DataOutputStream out =
         new DataOutputStream(
             new FileOutputStream("data.bin"))) {

    out.writeInt(100);
    out.writeLong(10000L);
    out.writeBoolean(true);
    out.writeDouble(3.14);
    out.writeUTF("Hello Java");
}



try (DataInputStream in =
         new DataInputStream(
             new FileInputStream("data.bin"))) {

    int id = in.readInt();

    long score = in.readLong();

    boolean online = in.readBoolean();

    double value = in.readDouble();

    String name = in.readUTF();
}

note:
    DataInputStream 必须按照 DataOutputStram 写入顺序读


```

## 打印流
```java
PrintStream / PrintWriter

PrintStream out = System.out;

out.println("Hello");
out.println(100);
out.printf("name=%s, age=%d%n", "Tom", 20);




PrintWriter

try (PrintWriter writer =
         new PrintWriter("test.txt", StandardCharsets.UTF_8)) {

    writer.println("Hello");
    writer.printf("id=%d%n", 100);
}

note:
    PrintWriter 通常不会直接向调用者抛出写入过程中的IOException 可以使用checkError() 检测错误状态

```

## 文件操作 File
```java
java.io.File 表示文件系统中的文件或目录路径

它并不是文件内容本省,也不等同于打开文件描述符


基础操作

File file = new File("test.txt");

// 是否存在
boolean exists = file.exists();

// 是否是文件
boolean isFile = file.isFile();

// 是否是目录
boolean isDirectory = file.isDirectory();

// 文件大小
long size = file.length();

// 创建文件
file.createNewFile();

// 删除文件
file.delete();


目录操作
File dir = new File("data");

// 创建目录
dir.mkdir();

// 创建多级目录
dir.mkdirs();

// 获取目录下文件
File[] files = dir.listFiles();



File的局限
    File 主要提供路劲表示和传统文件操作能力


// 现代java 文件系统AIP 更加推荐
java.nio.file.Path
java.nio.file.Files



例子:

Path path = Path.of("test.txt");

Files.writeString(
    path,
    "Hello Java",
    StandardCharsets.UTF_8
);

String content = Files.readString(
    path,
    StandardCharsets.UTF_8
);


```

## RandomAccessFile
```java
可以在文件任意位置读写



例如:
try (RandomAccessFile file =
         new RandomAccessFile("data.bin", "rw")) {

    file.writeInt(100);
    file.writeInt(200);
    file.writeInt(300);

    // 跳到第二个 int 的位置
    file.seek(4);

    int value = file.readInt();

    System.out.println(value); // 200
}


```

## 资源管理
```java
public interface Closeable extends AutoCloseable {

    void close() throws IOException;
}


用于关闭资源



public interface Flushable {

    void flush() throws IOException;
}

用于刷新缓冲数据。


try (
    InputStream in = new FileInputStream("input.txt");
    OutputStream out = new FileOutputStream("output.txt")
){


}


note:
    编译器会生成必要的资源关闭逻辑，即使发生异常也会尝试关闭资源。





```