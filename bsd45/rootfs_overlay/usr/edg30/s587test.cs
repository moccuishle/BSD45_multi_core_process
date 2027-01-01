using System;
using System.Collections;
using System.Collections.Generic;
using System.IO;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;

interface IS587Shape { string Name(); int Sides(); }

struct S587Square : IS587Shape
{
    public string Name() { return "square"; }
    public int Sides() { return 4; }
}

class S587Box<T>
{
    public static int Created = 0;
    public T Value;
    public S587Box(T v) { Value = v; Created++; }
}

class S587Num<T> where T : IComparable
{
    public static T Max(T a, T b) { return a.CompareTo(b) >= 0 ? a : b; }
}

class S587Named
{
    public int Age;
    private int secret = 7;
    private string label;
    public S587Named() { label = "def"; }
    public S587Named(string s) { label = s; }
    public string Label { get { return label; } set { label = value; } }
    public int Add(int a, int b) { return a + b + secret; }
    public static int Twice(int x) { return x * 2; }
}

class S587EventArgs : EventArgs
{
    public int Code;
    public S587EventArgs(int c) { Code = c; }
}

delegate int S587Op(int a, int b);
delegate void S587Evt(object sender, S587EventArgs e);

class S587Test
{
    static int pass = 0;
    static int fail = 0;

    static void Check(string name, bool ok)
    {
        File.AppendAllText("/mnt/tmp/s587_prog.txt", "CHK " + name + " " + (ok ? "PASS" : "FAIL") + "\n");
        if (ok) { pass++; Console.WriteLine("PASS " + name); }
        else { fail++; Console.WriteLine("FAIL " + name); }
        Console.Out.Flush();
    }

    static void Mark(string m)
    {
        File.AppendAllText("/mnt/tmp/s587_prog.txt", m + "\n");
    }

    static bool Near(double a, double b, double eps)
    {
        double d = a - b;
        if (d < 0) d = -d;
        return d <= eps;
    }

    static void TestGenericsAdv()
    {
        S587Box<int>.Created = 0;
        S587Box<int> bi = new S587Box<int>(42);
        S587Box<string> bs = new S587Box<string>("hi");
        Check("g2.static_per_t", S587Box<int>.Created == 1 && S587Box<string>.Created == 1);
        Check("g2.box_values", bi.Value == 42 && bs.Value == "hi");
        Check("g2.max_int", S587Num<int>.Max(3, 9) == 9 && S587Num<int>.Max(9, 3) == 9);
        Check("g2.max_str", S587Num<string>.Max("a", "b") == "b");
        Check("g2.default_int", default(int) == 0 && default(bool) == false);
        Check("g2.default_ref", default(string) == null);

        IS587Shape sh = new S587Square();
        Check("g2.struct_iface", sh.Name() == "square" && sh.Sides() == 4);

        List<int> nums = new List<int>();
        nums.AddRange(new int[] { 5, 1, 4, 2, 3 });
        nums.Sort();
        Check("g2.forall", nums.TrueForAll(delegate(int x) { return x >= 1 && x <= 5; }));
        int found = nums.Find(delegate(int x) { return x > 3; });
        Check("g2.find", found == 4);
        List<int> even = nums.FindAll(delegate(int x) { return x % 2 == 0; });
        Check("g2.findall", even.Count == 2 && even[0] == 2 && even[1] == 4);
        Check("g2.exists", nums.Exists(delegate(int x) { return x == 5; }));
        List<string> strs = nums.ConvertAll<string>(delegate(int x) { return (x * 2).ToString(); });
        Check("g2.convertall", strs.Count == 5 && strs[0] == "2" && strs[4] == "10");

        Dictionary<string, int> d = new Dictionary<string, int>();
        d["a"] = 1; d["b"] = 2; d["c"] = 3;
        int sum = 0;
        foreach (KeyValuePair<string, int> kv in d) sum += kv.Value;
        Check("g2.dict_enum", sum == 6 && d.Count == 3 && d.ContainsKey("b"));

        Nullable<int> ni = 5;
        Nullable<int> nn = null;
        Check("g2.nullable2", ni.HasValue && ni.Value == 5 && !nn.HasValue && nn.GetValueOrDefault() == 0);
    }

    static void TestReflectionAdv()
    {
        Type t = typeof(S587Named);
        object o = Activator.CreateInstance(t);
        Check("r2.activator", o != null && o is S587Named);
        object o2 = Activator.CreateInstance(t, new object[] { "arg" });
        Check("r2.activator_arg", ((S587Named)o2).Label == "arg");

        PropertyInfo pi = t.GetProperty("Label");
        pi.SetValue(o, "setp", null);
        Check("r2.prop_set", (string)pi.GetValue(o, null) == "setp");

        MethodInfo mi = t.GetMethod("Add");
        int r = (int)mi.Invoke(o, new object[] { 2, 3 });
        Check("r2.method_inst", r == 12);
        MethodInfo ms = t.GetMethod("Twice");
        Check("r2.method_static", (int)ms.Invoke(null, new object[] { 21 }) == 42);

        FieldInfo fi = t.GetField("Age");
        fi.SetValue(o, 33);
        Check("r2.field_inst", ((S587Named)o).Age == 33);

        Check("r2.issubclass", typeof(string).IsSubclassOf(typeof(object)) && !typeof(int).IsSubclassOf(typeof(string)));
        Check("r2.isvalue", typeof(int).IsValueType && !typeof(string).IsValueType);
        Check("r2.isenum", typeof(DayOfWeek).IsEnum && !typeof(int).IsEnum);

        Type self = Assembly.GetExecutingAssembly().GetType("S587Named");
        Check("r2.asm_gettype", self == typeof(S587Named));
        Type[] ifs = typeof(S587Square).GetInterfaces();
        Check("r2.getinterfaces", ifs.Length >= 1 && ifs[0] == typeof(IS587Shape));
    }

    static int Chain(int a, int b) { return a * 10 + b; }

    static void TestDelegatesAdv()
    {
        S587Op f = Chain;
        S587Op g = delegate(int a, int b) { return a + b; };
        Check("d2.single", f(1, 2) == 12 && g(1, 2) == 3);
        S587Op multi = (S587Op)Delegate.Combine(f, g);
        Check("d2.multicast_last", multi(1, 2) == 3);
        S587Op back = (S587Op)Delegate.Remove(multi, g);
        Check("d2.remove", back(1, 2) == 12);

        S587Named o = new S587Named("el");
        S587Evt h = delegate(object s, S587EventArgs e) { o.Age = e.Code; };
        h(o, new S587EventArgs(77));
        Check("d2.event_delegate", o.Age == 77);

        int captured = 0;
        ThreadStart ts = delegate() { captured = 55; };
        Thread th = new Thread(ts);
        th.Start();
        th.Join(5000);
        Check("d2.capture", captured == 55);
        Check("d2.dynamicinvoke", (int)f.DynamicInvoke(new object[] { 4, 5 }) == 45);
    }

    static Queue s587q = new Queue();
    static object s587locker = new object();
    static bool s587prodDone = false;
    static int s587consumed = 0;
    static int s587done = 0;
    static ManualResetEvent s587allDone = new ManualResetEvent(false);

    static void S587Prod()
    {
        for (int i = 1; i <= 20; i++)
        {
            lock (s587locker)
            {
                while (s587q.Count >= 4) Monitor.Wait(s587locker, 2000);
                s587q.Enqueue(i);
                Monitor.PulseAll(s587locker);
            }
            if (i % 5 == 0) Thread.Sleep(10);
        }
        lock (s587locker) { s587prodDone = true; Monitor.PulseAll(s587locker); }
    }

    static void S587Cons()
    {
        while (true)
        {
            int v = 0;
            lock (s587locker)
            {
                while (s587q.Count == 0 && !s587prodDone) Monitor.Wait(s587locker, 2000);
                if (s587q.Count == 0 && s587prodDone) break;
                v = (int)s587q.Dequeue();
                Monitor.PulseAll(s587locker);
            }
            if (v > 0) s587consumed++;
        }
    }

    static void S587PoolWork(object st)
    {
        Thread.Sleep(20);
        if (Interlocked.Increment(ref s587done) == 4) s587allDone.Set();
    }

    static void TestThreadsAdv()
    {
        s587q = new Queue();
        s587prodDone = false;
        s587consumed = 0;
        Thread prod = new Thread(new ThreadStart(S587Prod));
        Thread cons = new Thread(new ThreadStart(S587Cons));
        Mark("t2.start");
        prod.Start(); cons.Start();
        Mark("t2.joining");
        prod.Join(15000); cons.Join(15000);
        Mark("t2.joined");
        Check("t2.prodcons", s587consumed == 20);

        object sl = new object();
        bool a = Monitor.TryEnter(sl, 100);
        if (a) Monitor.Exit(sl);
        Check("t2.monitor_try", a);

        int ce = 10;
        int old1 = Interlocked.CompareExchange(ref ce, 20, 10);
        int old2 = Interlocked.CompareExchange(ref ce, 30, 11);
        int old3 = Interlocked.Exchange(ref ce, 99);
        Check("t2.interlocked2", old1 == 10 && ce == 99 && old2 == 20 && old3 == 20);

        s587done = 0;
        s587allDone = new ManualResetEvent(false);
        Mark("t2.pool.before");
        for (int i = 0; i < 4; i++)
            ThreadPool.QueueUserWorkItem(new WaitCallback(S587PoolWork));
        Mark("t2.pool.queued");
        Check("t2.pool4", s587allDone.WaitOne(15000, false) && s587done == 4);
        Mark("t2.curthread.before");
        Check("t2.curthread", Thread.CurrentThread.ManagedThreadId > 0 && Thread.CurrentThread.IsAlive);
        Mark("t2.end");
    }

    static void TestIOAdv()
    {
        string p = "/mnt/tmp/s587_fs.bin";
        byte[] wb = new byte[] { 10, 20, 30, 40, 50, 60, 70, 80 };
        using (FileStream fs = new FileStream(p, FileMode.Create, FileAccess.Write))
        {
            fs.Write(wb, 0, wb.Length);
        }
        using (FileStream fs = new FileStream(p, FileMode.Open, FileAccess.Read))
        {
            Check("io2.len", fs.Length == 8);
            fs.Seek(3, SeekOrigin.Begin);
            int b0 = fs.ReadByte();
            Check("io2.seek_byte", b0 == 40 && fs.Position == 4);
            byte[] rb = new byte[4];
            int got = fs.Read(rb, 0, 4);
            Check("io2.read", got == 4 && rb[0] == 50 && rb[3] == 80);
        }

        string p2 = "/mnt/tmp/s587_bin.dat";
        using (BinaryWriter bw = new BinaryWriter(new FileStream(p2, FileMode.Create, FileAccess.Write)))
        {
            bw.Write(123456789);
            bw.Write(2.5);
            bw.Write("text");
        }
        using (BinaryReader br = new BinaryReader(new FileStream(p2, FileMode.Open, FileAccess.Read)))
        {
            int iv = br.ReadInt32();
            double dv = br.ReadDouble();
            string sv = br.ReadString();
            Check("io2.binrw", iv == 123456789 && dv == 2.5 && sv == "text");
        }

        string c = "/mnt/tmp/s587_copy.bin";
        if (File.Exists(c)) File.Delete(c);
        File.Copy(p, c);
        Check("io2.copy", File.Exists(c) && new FileInfo(c).Length == 8);
        string mv = "/mnt/tmp/s587_moved.bin";
        if (File.Exists(mv)) File.Delete(mv);
        File.Move(c, mv);
        Check("io2.move", !File.Exists(c) && File.Exists(mv));

        string d1 = "/mnt/tmp/s587_d1";
        string d2 = "/mnt/tmp/s587_d2";
        if (Directory.Exists(d1)) Directory.Delete(d1, true);
        if (Directory.Exists(d2)) Directory.Delete(d2, true);
        Directory.CreateDirectory(d1 + "/nested");
        Check("io2.dir_nested", Directory.Exists(d1 + "/nested"));
        Directory.Move(d1, d2);
        Check("io2.dir_move", !Directory.Exists(d1) && Directory.Exists(d2 + "/nested"));
        Directory.Delete(d2, true);

        File.Delete(p);
        File.Delete(p2);
        File.Delete(mv);
        Check("io2.cleanup", !File.Exists(p) && !File.Exists(p2) && !File.Exists(mv));
    }

    static void TestMathAdv()
    {
        Check("m2.pi", Near(Math.PI, 3.14159265358979323846, 1e-15) && Near(Math.E, 2.71828182845904523536, 1e-15));
        Check("m2.sin", Near(Math.Sin(Math.PI / 6.0), 0.5, 1e-9));
        Check("m2.cos", Near(Math.Cos(Math.PI / 3.0), 0.5, 1e-9));
        Check("m2.tan", Near(Math.Tan(Math.PI / 4.0), 1.0, 1e-9));
        Check("m2.atan2", Near(Math.Atan2(1.0, 1.0), Math.PI / 4.0, 1e-9));
        Check("m2.asin", Near(Math.Asin(0.5), Math.PI / 6.0, 1e-9));
        Check("m2.acos", Near(Math.Acos(0.0), Math.PI / 2.0, 1e-9));
        Check("m2.exp", Near(Math.Exp(1.0), Math.E, 1e-9));
        Check("m2.log", Near(Math.Log(Math.E), 1.0, 1e-9));
        Check("m2.log10", Near(Math.Log10(1000.0), 3.0, 1e-9));
        Check("m2.pow", Near(Math.Pow(2.0, 10.0), 1024.0, 1e-9) && Near(Math.Pow(9.0, 0.5), 3.0, 1e-9));
        Check("m2.sqrt", Near(Math.Sqrt(2.0), 1.4142135623730951, 1e-12));
        Check("m2.sinh", Near(Math.Sinh(1.0), (Math.E - 1.0 / Math.E) / 2.0, 1e-9));
        Check("m2.cosh", Near(Math.Cosh(1.0), (Math.E + 1.0 / Math.E) / 2.0, 1e-9));
        Check("m2.tanh", Near(Math.Tanh(1.0), Math.Sinh(1.0) / Math.Cosh(1.0), 1e-9));
        Check("m2.floor_ceil", Math.Floor(-1.2) == -2.0 && Math.Ceiling(-1.2) == -1.0);
        Check("m2.round_away", Math.Round(2.5, MidpointRounding.AwayFromZero) == 3.0 &&
              Math.Round(-2.5, MidpointRounding.AwayFromZero) == -3.0);
        Check("m2.sign", Math.Sign(-5) == -1 && Math.Sign(0) == 0 && Math.Sign(5) == 1);
    }

    static void S587Thrower()
    {
        throw new InvalidOperationException("probe");
    }

    static void TestExceptionsAdv()
    {
        Mark("e2.xm.before");
        bool caughtXm = false;
        try { S587Thrower(); }
        catch (InvalidOperationException) { caughtXm = true; }
        Mark("e2.xm.after");
        Check("e2.cross_method", caughtXm);

        Mark("e2.nested.before");
        StringBuilder order = new StringBuilder();
        try
        {
            try { order.Append("a"); throw new Exception("inner"); }
            finally { order.Append("b"); }
        }
        catch (Exception) { order.Append("c"); }
        finally { order.Append("d"); }
        Mark("e2.nested.after");
        Check("e2.nested_finally", order.ToString() == "abcd");
    }

    static void TestStringsAdv()
    {
        StringBuilder sb = new StringBuilder("abc");
        sb.Append("def");
        sb.Insert(1, "X");
        sb.Replace("X", "Y");
        sb.Remove(0, 1);
        Check("s2.sb_ops", sb.ToString() == "Ybcdef");
        Check("s2.index", "banana".IndexOf("na") == 2 && "banana".LastIndexOf("na") == 4);
        Check("s2.sub2", "abcdef".Substring(2, 3) == "cde");
        Check("s2.trim2", "  hi  ".Trim() == "hi" && "xxhixx".Trim('x') == "hi");
        Check("s2.concat", string.Concat("a", "b", "c") == "abc" && string.Join("-", new string[] { "x", "y" }) == "x-y");
        Check("s2.compare", string.Compare("a", "b") < 0 && "abc".Equals("ABC", StringComparison.OrdinalIgnoreCase));
        Check("s2.pad", "7".PadLeft(3, '0') == "007" && "7".PadRight(2, '.') == "7.");
    }

    [DllImport("librotor_pal.so", EntryPoint = "socket")]
    static extern int raw_socket(int domain, int type, int proto);

    [DllImport("librotor_pal.so", EntryPoint = "close")]
    static extern int raw_close(int fd);

    static void TestNetAndGc()
    {
        int s = raw_socket(2, 1, 0);
        bool sOk = s >= 0;
        if (sOk) raw_close(s);
        Check("p2.net_socket", sOk);

        List<object> keep = new List<object>();
        for (int i = 0; i < 200; i++) keep.Add(new int[100]);
        keep.Clear();
        WeakReference wr = new WeakReference(new object());
        GC.Collect();
        GC.WaitForPendingFinalizers();
        GC.Collect();
        Check("g2.gc", !wr.IsAlive || wr.Target == null);
        Check("g2.gc_alloc", new byte[1024 * 1024].Length == 1024 * 1024);
    }

    static void Main()
    {
        File.WriteAllText("/mnt/tmp/s587_prog.txt", "start\n");
        Console.WriteLine("S587TEST start");
        Mark("generics");
        TestGenericsAdv();
        Mark("reflection");
        TestReflectionAdv();
        Mark("delegates");
        TestDelegatesAdv();
        Mark("threads");
        TestThreadsAdv();
        Mark("io");
        TestIOAdv();
        Mark("math");
        TestMathAdv();
        Mark("exceptions");
        TestExceptionsAdv();
        Mark("strings");
        TestStringsAdv();
        Mark("netgc");
        TestNetAndGc();
        Mark("done");
        Console.WriteLine("S587TEST done pass=" + pass + " fail=" + fail);
    }
}
