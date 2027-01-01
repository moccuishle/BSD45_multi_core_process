using System;
using System.Collections;
using System.Collections.Generic;
using System.IO;
using System.Text;
using System.Threading;
using System.Reflection;
using System.Runtime.InteropServices;

class S583Test
{
    static int pass = 0;
    static int fail = 0;

    static void Check(string name, bool ok)
    {
        if (ok) { pass++; Console.WriteLine("PASS " + name); }
        else { fail++; Console.WriteLine("FAIL " + name); }
    }

    static void TestMath()
    {
        Check("math.sin0", Math.Abs(Math.Sin(0.0)) < 1e-12);
        Check("math.cos0", Math.Cos(0.0) == 1.0);
        Check("math.sin_halfpi", Math.Abs(Math.Sin(Math.PI / 2.0) - 1.0) < 1e-12);
        Check("math.cos_pi", Math.Abs(Math.Cos(Math.PI) + 1.0) < 1e-12);
        Check("math.tan_q", Math.Abs(Math.Tan(Math.PI / 4.0) - 1.0) < 1e-12);
        Check("math.sqrt2", Math.Abs(Math.Sqrt(2.0) - 1.4142135623730951) < 1e-12);
        Check("math.pow", Math.Abs(Math.Pow(2.0, 10.0) - 1024.0) < 1e-9);
        Check("math.exp1", Math.Abs(Math.Exp(1.0) - 2.718281828459045) < 1e-12);
        Check("math.loge", Math.Abs(Math.Log(Math.E) - 1.0) < 1e-12);
        Check("math.log10", Math.Abs(Math.Log10(1000.0) - 3.0) < 1e-12);
        Check("math.floor", Math.Floor(1.9) == 1.0 && Math.Floor(-1.1) == -2.0);
        Check("math.ceil", Math.Ceiling(1.1) == 2.0 && Math.Ceiling(-1.9) == -1.0);
        Check("math.atan2", Math.Abs(Math.Atan2(1.0, 1.0) - Math.PI / 4.0) < 1e-12);
        Check("math.asin", Math.Abs(Math.Asin(0.5) - Math.PI / 6.0) < 1e-12);
        Check("math.acos", Math.Abs(Math.Acos(0.5) - Math.PI / 3.0) < 1e-12);
        Check("math.sinh", Math.Abs(Math.Sinh(1.0) - 1.1752011936438014) < 1e-12);
        Check("math.cosh", Math.Abs(Math.Cosh(1.0) - 1.5430806348152437) < 1e-12);
        Check("math.tanh", Math.Abs(Math.Tanh(1.0) - 0.7615941559557649) < 1e-12);
        Check("math.abs", Math.Abs(-3.5) == 3.5);
        double x = 0.7;
        Check("math.identity", Math.Abs(Math.Sin(x) * Math.Sin(x) + Math.Cos(x) * Math.Cos(x) - 1.0) < 1e-12);
    }

    static void TestCollections()
    {
        List<int> l = new List<int>();
        for (int i = 0; i < 5; i++) l.Add(i * i);
        int s = 0;
        foreach (int v in l) s += v;
        Check("list", l.Count == 5 && s == 30);
        Dictionary<string, int> d = new Dictionary<string, int>();
        d["a"] = 1; d["b"] = 2;
        Check("dict", d.Count == 2 && d["b"] == 2 && d.ContainsKey("a"));
        ArrayList al = new ArrayList();
        al.Add("x"); al.Add("y");
        Check("arraylist", al.Count == 2 && (string)al[1] == "y");
        Hashtable ht = new Hashtable();
        ht["k"] = 42;
        Check("hashtable", ht.Contains("k") && (int)ht["k"] == 42);
    }

    static void TestStrings()
    {
        string s = "Hello S583";
        Check("str.len", s.Length == 10);
        Check("str.sub", s.Substring(6) == "S583");
        Check("str.up", s.ToUpper() == "HELLO S583");
        Check("str.index", s.IndexOf("S5") == 6);
        Check("str.split", s.Split(' ').Length == 2);
        Check("str.replace", s.Replace("S583", "CLR") == "Hello CLR");
        StringBuilder sb = new StringBuilder();
        sb.Append("ab"); sb.Append(12); sb.Append('c');
        Check("sb", sb.ToString() == "ab12c");
        Check("str.fmt", String.Format("{0}-{1}", 7, "z") == "7-z");
    }

    static void TestExceptions()
    {
        int fc = 0;
        int r = 0;
        try
        {
            try { throw new InvalidOperationException("boom"); }
            finally { fc++; }
        }
        catch (InvalidOperationException e) { r = e.Message == "boom" ? 1 : 2; }
        Check("exc", fc == 1 && r == 1);
    }

    class Box { public int v; public Box(int x) { v = x; } }

    static void TestOop()
    {
        Box b = new Box(9);
        Check("oop", b.v == 9);
        int[] arr = new int[4];
        for (int i = 0; i < arr.Length; i++) arr[i] = i + 1;
        int sum = 0;
        foreach (int v in arr) sum += v;
        Check("array", arr.Length == 4 && sum == 10);
        Check("enum", (int)DayOfWeek.Friday == 5);
        object o = 123;
        Check("boxing", ((int)o) == 123);
    }

    static void TestReflection()
    {
        Type t = typeof(Box);
        Check("refl.type", t.Name == "Box");
        Box b = new Box(5);
        FieldInfo fi = t.GetField("v");
        Check("refl.field", fi != null && (int)fi.GetValue(b) == 5);
        MethodInfo mi = typeof(string).GetMethod("ToUpper", Type.EmptyTypes);
        Check("refl.method", mi != null && (string)mi.Invoke("abc", null) == "ABC");
    }

    static void TestIO()
    {
        string path = "/mnt/tmp/s583_io.txt";
        File.WriteAllText(path, "line1\nline2\n");
        string back = File.ReadAllText(path);
        Check("io.file", back == "line1\nline2\n");
        string[] lines = File.ReadAllLines(path);
        Check("io.lines", lines.Length == 2 && lines[1] == "line2");
        MemoryStream ms = new MemoryStream();
        byte[] data = { 1, 2, 3, 4 };
        ms.Write(data, 0, data.Length);
        Check("io.memstream", ms.Length == 4);
    }

    static volatile int tcount = 0;
    static void Worker()
    {
        for (int i = 0; i < 100; i++)
        {
            lock (typeof(S583Test)) { tcount++; }
        }
    }

    static void TestThreads()
    {
        tcount = 0;
        Thread t1 = new Thread(new ThreadStart(Worker));
        Thread t2 = new Thread(new ThreadStart(Worker));
        t1.Start(); t2.Start();
        t1.Join(); t2.Join();
        Check("thread.count", tcount == 200);
    }

    static void TestDateTime()
    {
        DateTime now = DateTime.Now;
        Check("dt.year", now.Year >= 2020);
        DateTime d = new DateTime(2026, 12, 30, 1, 2, 3);
        Check("dt.ctor", d.Year == 2026 && d.Month == 12 && d.Day == 30);
        TimeSpan ts = new TimeSpan(1, 0, 0);
        Check("dt.span", ts.TotalSeconds == 3600.0);
    }

    static void TestGc()
    {
        int sum = 0;
        for (int i = 0; i < 50; i++)
        {
            byte[] b = new byte[4096];
            b[0] = (byte)i;
            sum += b[0];
        }
        GC.Collect();
        Check("gc", sum == (49 * 50 / 2));
    }

    delegate int DelegateAdd(int a, int b);
    static int AddImpl(int a, int b) { return a + b; }

    static void TestDelegate()
    {
        DelegateAdd d = new DelegateAdd(AddImpl);
        Check("delegate", d(2, 3) == 5);
    }

    static void TestMathExt()
    {
        Check("math.round2", Math.Abs(Math.Round(1.23456, 3) - 1.235) < 1e-12);
        Check("math.sign", Math.Sign(-7) == -1 && Math.Sign(7) == 1 && Math.Sign(0) == 0);
        Check("math.minmax", Math.Min(3.5, 2.5) == 2.5 && Math.Max(3, 9) == 9);
        double s = Math.Sqrt(2.0);
        Check("math.powfrac", Math.Abs(Math.Pow(2.0, 0.5) - s) < 1e-12);
        double e = Math.Exp(2.0);
        Check("math.explog", Math.Abs(Math.Log(e) - 2.0) < 1e-12);
        Check("math.log10_2", Math.Abs(Math.Log10(0.01) + 2.0) < 1e-12);
    }

    class Pair<A, B>
    {
        public A First;
        public B Second;
        public Pair(A a, B b) { First = a; Second = b; }
    }

    static T GenMax<T>(T a, T b) where T : IComparable<T>
    {
        return a.CompareTo(b) >= 0 ? a : b;
    }

    static void TestGenerics()
    {
        Pair<string, int> p = new Pair<string, int>("x", 42);
        Check("gen.pair", p.First == "x" && p.Second == 42);
        Check("gen.method", GenMax(3, 9) == 9 && GenMax("a", "b") == "b");
        List<Pair<int, int>> lp = new List<Pair<int, int>>();
        lp.Add(new Pair<int, int>(1, 2));
        lp.Add(new Pair<int, int>(3, 4));
        Check("gen.list", lp.Count == 2 && lp[1].Second == 4);
        Dictionary<int, string> di = new Dictionary<int, string>();
        di[1] = "one"; di[2] = "two";
        Check("gen.dict", di[2] == "two" && di.ContainsKey(1));
        Queue q = new Queue();
        q.Enqueue(1); q.Enqueue(2);
        Check("coll.queue", q.Count == 2 && (int)q.Dequeue() == 1 && (int)q.Peek() == 2);
        Stack st = new Stack();
        st.Push(5); st.Push(6);
        Check("coll.stack", (int)st.Pop() == 6 && (int)st.Peek() == 5);
        int? nx = null;
        int? ny = 7;
        Check("gen.nullable", !nx.HasValue && ny.HasValue && ny.Value == 7);
    }

    delegate void Notify();
    static int evCount = 0;
    static void EvH1() { evCount++; }
    static void EvH2() { evCount += 10; }

    class Emitter
    {
        public event Notify OnPing;
        public void Ping() { if (OnPing != null) OnPing(); }
    }

    static void TestEvents()
    {
        evCount = 0;
        Emitter em = new Emitter();
        Notify n = new Notify(EvH1);
        n += new Notify(EvH2);
        em.OnPing += n;
        em.Ping();
        Check("event.raise", evCount == 11);
        Delegate[] list = n.GetInvocationList();
        Check("event.list", list.Length == 2);
        Notify n2 = (Notify)Delegate.Remove(n, new Notify(EvH1));
        em.Ping();
        evCount = 0;
        n2();
        Check("event.remove", evCount == 10);
    }

    class PropBox
    {
        private int x;
        public int X
        {
            get { return x; }
            set { x = value * 2; }
        }
        public PropBox(int v) { x = v; }
    }

    static void TestReflectionExt()
    {
        Type lt = typeof(List<int>);
        Check("refl.generic", lt.IsGenericType && lt.GetGenericArguments()[0] == typeof(int));
        Type pt = typeof(PropBox);
        object o = Activator.CreateInstance(pt, new object[] { 4 });
        PropertyInfo pi = pt.GetProperty("X");
        pi.SetValue(o, 9, null);
        Check("refl.prop", (int)pi.GetValue(o, null) == 18);
        Check("refl.enum", Enum.GetNames(typeof(DayOfWeek)).Length == 7);
        Check("refl.asm", Assembly.GetExecutingAssembly() != null);
    }

    static void TestExceptionExt()
    {
        int order = 0;
        using (ResDispose rd = new ResDispose())
        {
            order = 1;
        }
        Check("using.dispose", order == 1 && ResDispose.disposed);
        int caught = 0;
        try
        {
            try { throw new ArgumentException("ae"); }
            catch (ArgumentException) { caught = 1; throw; }
        }
        catch (ArgumentException e) { if (e.Message == "ae") caught += 10; }
        Check("exc.rethrow", caught == 11);
        bool ok = false;
        try { throw new CustomEx(); }
        catch (CustomEx) { ok = true; }
        Check("exc.custom", ok);
    }

    class ResDispose : IDisposable
    {
        public static bool disposed = false;
        public void Dispose() { disposed = true; }
    }

    class CustomEx : Exception
    {
        public CustomEx() : base("custom") { }
    }

    static void TestIOExt()
    {
        string p = "/mnt/tmp/s583_bin.dat";
        byte[] wb = new byte[300];
        for (int i = 0; i < wb.Length; i++) wb[i] = (byte)(i & 0xFF);
        FileStream fs = new FileStream(p, FileMode.Create, FileAccess.Write);
        fs.Write(wb, 0, wb.Length);
        fs.Close();
        FileStream fr = new FileStream(p, FileMode.Open, FileAccess.Read);
        byte[] rb = new byte[300];
        int got = fr.Read(rb, 0, 300);
        fr.Seek(10, SeekOrigin.Begin);
        int one = fr.ReadByte();
        fr.Close();
        Check("io.fs", got == 300 && rb[7] == wb[7] && rb[299] == wb[299] && one == wb[10]);

        string p2 = "/mnt/tmp/s583_bin2.dat";
        FileStream fw = new FileStream(p2, FileMode.Create, FileAccess.Write);
        BinaryWriter bw = new BinaryWriter(fw);
        bw.Write(123456789);
        bw.Write(3.5);
        bw.Write("xyz");
        bw.Close();
        FileStream fd = new FileStream(p2, FileMode.Open, FileAccess.Read);
        BinaryReader br = new BinaryReader(fd);
        int bi = br.ReadInt32();
        double bd = br.ReadDouble();
        string bs = br.ReadString();
        br.Close();
        Check("io.binary", bi == 123456789 && bd == 3.5 && bs == "xyz");

        string dir = "/mnt/tmp/s583_dir";
        Directory.CreateDirectory(dir);
        string f1 = Path.Combine(dir, "a.txt");
        string f2 = Path.Combine(dir, "b.txt");
        File.WriteAllText(f1, "abc");
        File.Copy(f1, f2, true);
        string rt = File.ReadAllText(f2);
        File.Delete(f1);
        File.Delete(f2);
        Directory.Delete(dir);
        Check("io.dir", rt == "abc" && !File.Exists(f1) && !Directory.Exists(dir));
    }

    static object pulseGate = new object();
    static bool pulseWoke = false;
    static void PulseWaiter()
    {
        lock (pulseGate)
        {
            Monitor.Wait(pulseGate);
            pulseWoke = true;
        }
    }

    static AutoResetEvent are = new AutoResetEvent(false);
    static void AutoSetter() { Thread.Sleep(50); are.Set(); }

    static ManualResetEvent poolDone = new ManualResetEvent(false);
    static int poolFlag = 0;
    static void PoolWork(object state) { poolFlag = (int)state; poolDone.Set(); }

    static AutoResetEvent timerDone = new AutoResetEvent(false);
    static int timerFired = 0;
    static void TimerCb(object state) { timerFired++; timerDone.Set(); }

    static void TestThreadsExt()
    {
        object mon = new object();
        DateTime t0 = DateTime.UtcNow;
        bool sig;
        lock (mon) { sig = Monitor.Wait(mon, 150); }
        DateTime t1 = DateTime.UtcNow;
        double ms = (t1 - t0).TotalMilliseconds;
        Check("thread.mon_timeout", !sig && ms >= 80.0 && ms < 5000.0);

        ManualResetEvent mre = new ManualResetEvent(false);
        mre.Set();
        bool m1 = mre.WaitOne(0, false);
        mre.Reset();
        bool m2 = mre.WaitOne(100, false);
        Check("thread.mre", m1 && !m2);

        are = new AutoResetEvent(false);
        Thread ta = new Thread(new ThreadStart(AutoSetter));
        ta.Start();
        bool a1 = are.WaitOne(2000, false);
        bool a2 = are.WaitOne(50, false);
        ta.Join();
        Check("thread.are", a1 && !a2);

        pulseWoke = false;
        Thread tp = new Thread(new ThreadStart(PulseWaiter));
        tp.Start();
        Thread.Sleep(100);
        lock (pulseGate) { Monitor.PulseAll(pulseGate); }
        tp.Join();
        Check("thread.pulse", pulseWoke);

        poolFlag = 0;
        poolDone = new ManualResetEvent(false);
        ThreadPool.QueueUserWorkItem(new WaitCallback(PoolWork), 77);
        bool pd = poolDone.WaitOne(5000, false);
        Check("thread.pool", pd && poolFlag == 77);

        timerFired = 0;
        timerDone = new AutoResetEvent(false);
        Timer tm = new Timer(new TimerCallback(TimerCb), null, 100, Timeout.Infinite);
        bool td = timerDone.WaitOne(3000, false);
        tm.Dispose();
        Check("thread.timer", td && timerFired == 1);

        int iv = 0;
        Interlocked.Increment(ref iv);
        int old = Interlocked.CompareExchange(ref iv, 10, 1);
        Check("thread.interlocked", iv == 10 && old == 1);
    }

    static void TestDateTimeExt()
    {
        DateTime u = DateTime.UtcNow;
        Check("dt.utc", u.Year >= 2020);
        TimeSpan off = TimeZone.CurrentTimeZone.GetUtcOffset(DateTime.Now);
        Check("dt.offset", Math.Abs(off.TotalHours) <= 14.0);
        DateTime d = new DateTime(2026, 1, 2);
        Check("dt.fmt", d.ToString("yyyy-MM-dd") == "2026-01-02");
        DateTime d2 = d.AddDays(30);
        Check("dt.add", d2.Month == 2 && d2.Day == 1);
    }

    static void TestGcMem()
    {
        byte[][] blocks = new byte[6][];
        for (int i = 0; i < blocks.Length; i++)
        {
            blocks[i] = new byte[8 * 1024 * 1024];
            for (int j = 0; j < blocks[i].Length; j += 4096) blocks[i][j] = (byte)(i + j);
        }
        bool ok = blocks[5] != null && blocks[5].Length == 8 * 1024 * 1024;
        for (int i = 0; i < blocks.Length; i++) blocks[i] = null;
        GC.Collect();
        byte[][] again = new byte[4][];
        for (int i = 0; i < again.Length; i++) again[i] = new byte[8 * 1024 * 1024];
        for (int i = 0; i < again.Length; i++) if (again[i] == null) ok = false;
        Check("gc.large64m", ok);
    }

    [DllImport("librotor_pal.so")]
    static extern uint GetCurrentProcessId();

    [DllImport("librotor_pal.so")]
    static extern int GetTickCount();

    [DllImport("librotor_pal.so", EntryPoint = "strlen", CharSet = CharSet.Ansi)]
    static extern uint NativeStrLen(string s);

    [DllImport("librotor_pal.so")]
    static extern int socket(int domain, int type, int protocol);

    [DllImport("librotor_pal.so")]
    static extern int close(int fd);

    static void TestPInvoke()
    {
        uint pid = GetCurrentProcessId();
        Check("pinv.pid", pid != 0);
        int tick = GetTickCount();
        Check("pinv.tick", tick >= 0);
        uint sl = NativeStrLen("abcde");
        Check("pinv.strlen", sl == 5);
        int sk = socket(2, 1, 0);
        bool skOk = sk >= 0;
        if (skOk) close(sk);
        Check("net.socket", skOk);
    }

    static void Main()
    {
        Console.WriteLine("S583TEST start");
        TestMath();
        TestCollections();
        TestStrings();
        TestExceptions();
        TestOop();
        TestReflection();
        TestIO();
        TestThreads();
        TestDateTime();
        TestGc();
        TestDelegate();
        TestMathExt();
        TestGenerics();
        TestEvents();
        TestReflectionExt();
        TestExceptionExt();
        TestIOExt();
        TestThreadsExt();
        TestDateTimeExt();
        TestGcMem();
        TestPInvoke();
        Console.WriteLine("S583TEST done pass=" + pass + " fail=" + fail);
    }
}
