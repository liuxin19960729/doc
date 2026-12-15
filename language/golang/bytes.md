# bytes
## 01search
### 判断[] byte 是否包含
```golang
s := []byte("Go gopher is a 刘 gopher")
// 是否包含
fmt.Println("Container", bytes.Contains(s, []byte("gopher")))
// 前缀
fmt.Println("HasPrefix", bytes.HasPrefix(s, []byte("Go")))
// 后缀
fmt.Println("HasSuffix", bytes.HasSuffix(s, []byte("gopher")))
//chars 里面的 char 是否存在
fmt.Println("ContainAny", bytes.ContainsAny(s, "czys"))
// rune 是否存在
fmt.Println("ContainsRune", bytes.ContainsRune(s, 'G'))
fmt.Println("ContainsFunc", bytes.ContainsFunc(s, func(r rune) bool { return r == '刘' }))
```

### 位置 -1 表示没哟
```golang
// left->right 第一个 位置
fmt.Println("Index", bytes.Index(s, []byte("gopher")))
//left->right 最后一个 位置
fmt.Println("LastIndex", bytes.LastIndex(s, []byte("gopher")))
// byte 在 [] byte 位置
fmt.Println("IndexByte", bytes.IndexByte(s, 'g'))
// 返回 'g' 'o' 第一个在 [] byte 出现的位置
fmt.Println("IndexAny", bytes.IndexAny(s, "go"))
fmt.Println("IndexFunc", bytes.IndexFunc(s, func(r rune) bool { return r == 'a' }))
```
### 计数
```golang
fmt.Println("Count gopher", bytes.Count(s, []byte("gopher")))
// note: seq 为 len(seq)==0 返回的是 utf8.RuneCountInString(s) + 1
fmt.Println("Count 空 sep", bytes.Count([]byte("five"), []byte("")))
```
### 比较
```golang

	// 比较
a, b := []byte("apple"), []byte("banana")
// <0 a less b  >0 agrater 0
fmt.Println("Compare apple,banana:", bytes.Compare(a, b))
fmt.Println("Equal:", bytes.Equal(a, a))
// 表示的字符串视为 utf-8 字符串 EqualFold 忽略大小写
fmt.Println("EqualFold Go/GO:", bytes.EqualFold([]byte("Go"), []byte("GO")))

```
### 要点
```
Index* 返回 字节下标
ContainsAny 第二个参数是string(char 集合)
空 seq Count 
```

## 02 cut
```golang
// 场景：解析 HTTP 头的一行 "Content-Type: text/html; charset=utf-8"
line := []byte("Content-Type: text/html; charset=utf-8")
// 去掉前缀
rest, ok := bytes.CutPrefix(line, []byte("Content-Type: "))
fmt.Printf("1) CutPrefix ok=%v rest=%q\n", ok, rest)
// 以 第一个 seq 位置开始切 note: 如果不存在 seq 返回 s,nil,false
mine, params, found := bytes.Cut(rest, []byte(";"))
fmt.Printf("Cut found:%v mine:%q param:%q\n", found, mine, params)
// 去掉固定后缀
before, found := bytes.CutSuffix(params, []byte("=utf-8"))
fmt.Printf("found:%v before:%q\n", found, before)
// 按最后一个分隔符切
path := []byte("a/b/c/readme.md")
dir, file, found := bytes.CutLast(path, []byte("/"))
fmt.Printf("found:%v dir:%q file:%q \n", found, dir, file)
// note Cut 发挥的是子切片 不是拷贝
line2 := []byte("hello world")
hello, world, _ := bytes.Cut(line2, []byte(" "))
line2[0] = 'J'
fmt.Printf("hello:%q\n", hello)
fmt.Printf("line2:%q\n", line2)
// 独立副本
copied := bytes.Clone(world)
copied[0] = 'Q'
fmt.Printf("copied:%q\n", copied)
fmt.Printf("world:%q\n", world)
```

### 要点
```
Cut/CutPrefix/CutSuffix/Split/Trim* 返回的都是原切片的别名 ,改返回值数据跟着变 

要独立数据用Clone.

CutPrefix+Cut 用来解析 key:value 非常顺手

```

## 03 split
```golang
row := []byte("alice,30,beijing")
// 全部切开
lst := bytes.Split(row, []byte(","))
fmt.Printf("%q\n", lst)
row[0] = 'A'
fmt.Printf("%q\n", lst)
fmt.Printf("%q\n", row)
// 最多切 N 段
lst2 := bytes.SplitN(row, []byte(","), 2)
fmt.Printf("%q\n", lst2)
fmt.Printf("%q\n", row)
// note n ==0 返回 nil
lst3 := bytes.SplitN(row, []byte(","), 0)
fmt.Printf("%v\n", lst3 == nil)
// SplitAfter 分段  seq 保留
row[0] = 'a'
lst4 := bytes.SplitAfter(row, []byte(","))
fmt.Printf("%q\n", lst4)
// 按照 utf8 每个字符挨个切
fmt.Printf("%q\n", bytes.Split([]byte("曹ab"), []byte("")))
//连续空白切 首位 空白自动去掉
fmt.Printf("5) Fields: %q\n", bytes.Fields([]byte("  foo\t bar \n baz  ")))
// bytes.FieldsFunc 自定义切
// 返回迭代器对象
//bytes.Lines()
//bytes.SplitSeq()
```
## 04 trimmodify

### Trim 家族
```golang
// Trim 家族
raw := []byte("  \t hello,  world \n\n")
// 渠道收尾 空白
fmt.Printf("	TrimSpace: %q\n", bytes.TrimSpace(raw))
// cutset utf-8 char 去掉 string 前后包含 cutset char 去掉
fmt.Printf("	Trim cutset: %q\n", bytes.Trim([]byte("xxhelloxx"), "x"))
//cutset utf-8 char 去掉 string left
fmt.Printf("	TrimLeft:%q\n", bytes.TrimLeft([]byte("xxhelloxx"), "x"))
fmt.Printf("	TrimRight: %q\n", bytes.TrimRight([]byte("123abc123"), "0123456789"))
// 去掉前缀
fmt.Printf("	TrimPrefix: %q\n", bytes.TrimPrefix([]byte("v1.2.3"), []byte("v")))
// 去掉后缀
fmt.Printf("	TrimSuffix: %q\n", bytes.TrimSuffix([]byte("main.go"), []byte(".go")))
// 自定义 去掉 - utf8
fmt.Printf("   TrimFunc: %q\n", bytes.TrimFunc([]byte("---hello---"), func(r rune) bool {
	return r == '-'
}))
```
### 替换(返回 新切片，原数据不变)
```golang
src := []byte("one two two two")
// n 表示替换几个 -1 表示全部替换
fmt.Printf("Replace n=1:%q\n", bytes.Replace(src, []byte("two"), []byte("three"), 1))
fmt.Printf("ReplaceAll:%q\n", bytes.ReplaceAll(src, []byte("two"), []byte("three")))
// 打印原数据 看原数据是否改变
fmt.Printf("src:%q\n", src)
```