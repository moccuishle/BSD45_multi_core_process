using System;
using System.IO;
using System.Runtime.InteropServices;

class S588Test
{
    static int pass = 0;
    static int fail = 0;

    static void Check(string name, bool ok)
    {
        File.AppendAllText("/mnt/tmp/s588_prog.txt", "CHK " + name + " " + (ok ? "PASS" : "FAIL") + "\n");
        if (ok) { pass++; Console.WriteLine("PASS " + name); }
        else { fail++; Console.WriteLine("FAIL " + name); }
        Console.Out.Flush();
    }

    [DllImport("librotor_pal.so", EntryPoint = "socket")]
    static extern int sk_socket(int domain, int type, int proto);

    [DllImport("librotor_pal.so", EntryPoint = "bind")]
    static extern int sk_bind(int fd, byte[] addr, int len);

    [DllImport("librotor_pal.so", EntryPoint = "listen")]
    static extern int sk_listen(int fd, int backlog);

    [DllImport("librotor_pal.so", EntryPoint = "accept")]
    static extern int sk_accept(int fd, byte[] addr, ref int alen);

    [DllImport("librotor_pal.so", EntryPoint = "connect")]
    static extern int sk_connect(int fd, byte[] addr, int len);

    [DllImport("librotor_pal.so", EntryPoint = "getsockname")]
    static extern int sk_getsockname(int fd, byte[] addr, ref int alen);

    [DllImport("librotor_pal.so", EntryPoint = "setsockopt")]
    static extern int sk_setsockopt(int fd, int level, int optname, ref int optval, int optlen);

    [DllImport("librotor_pal.so", EntryPoint = "getsockopt")]
    static extern int sk_getsockopt(int fd, int level, int optname, ref int optval, ref int optlen);

    [DllImport("librotor_pal.so", EntryPoint = "send")]
    static extern int sk_send(int fd, byte[] buf, int len, int flags);

    [DllImport("librotor_pal.so", EntryPoint = "recv")]
    static extern int sk_recv(int fd, byte[] buf, int len, int flags);

    [DllImport("librotor_pal.so", EntryPoint = "sendto")]
    static extern int sk_sendto(int fd, byte[] buf, int len, int flags, byte[] addr, int alen);

    [DllImport("librotor_pal.so", EntryPoint = "recvfrom")]
    static extern int sk_recvfrom(int fd, byte[] buf, int len, int flags, byte[] addr, ref int alen);

    [DllImport("librotor_pal.so", EntryPoint = "select")]
    static extern int sk_select(int nfds, byte[] r, byte[] w, byte[] e, byte[] tv);

    [DllImport("librotor_pal.so", EntryPoint = "close")]
    static extern int sk_close(int fd);

    static byte[] MakeAddr(int port)
    {
        byte[] a = new byte[16];
        a[0] = 16;
        a[1] = 2;
        a[2] = (byte)((port >> 8) & 0xff);
        a[3] = (byte)(port & 0xff);
        a[4] = 127;
        a[5] = 0;
        a[6] = 0;
        a[7] = 1;
        return a;
    }

    static int PortOf(byte[] a)
    {
        return (a[2] << 8) | a[3];
    }

    static void SetBit(byte[] set, int fd)
    {
        set[fd >> 3] |= (byte)(1 << (fd & 7));
    }

    static bool GetBit(byte[] set, int fd)
    {
        return (set[fd >> 3] & (1 << (fd & 7))) != 0;
    }

    static byte[] MakeTv(int sec, int usec)
    {
        byte[] tv = new byte[8];
        byte[] a = BitConverter.GetBytes(sec);
        byte[] b = BitConverter.GetBytes(usec);
        Array.Copy(a, 0, tv, 0, 4);
        Array.Copy(b, 0, tv, 4, 4);
        return tv;
    }

    static void TestUdp()
    {
        int s1 = sk_socket(2, 2, 0);
        int s2 = sk_socket(2, 2, 0);
        Check("udp.socket", s1 >= 0 && s2 >= 0);
        if (s1 < 0 || s2 < 0) { if (s1 >= 0) sk_close(s1); if (s2 >= 0) sk_close(s2); return; }

        byte[] a1 = MakeAddr(0);
        byte[] a2 = MakeAddr(0);
        bool b1 = sk_bind(s1, a1, 16) == 0;
        bool b2 = sk_bind(s2, a2, 16) == 0;
        Check("udp.bind", b1 && b2);
        byte[] bound1 = new byte[16];
        byte[] bound2 = new byte[16];
        int l1 = 16, l2 = 16;
        bool n1 = sk_getsockname(s1, bound1, ref l1) == 0 && l1 == 16 && PortOf(bound1) > 0;
        bool n2 = sk_getsockname(s2, bound2, ref l2) == 0 && l2 == 16 && PortOf(bound2) > 0;
        Check("udp.getsockname", n1 && n2);

        byte[] rset = new byte[32];
        SetBit(rset, s1);
        int nr = sk_select(s1 + 1, rset, null, null, MakeTv(0, 0));
        Check("udp.select_idle", nr == 0 && !GetBit(rset, s1));

        byte[] msg = new byte[1200];
        for (int i = 0; i < msg.Length; i++) msg[i] = (byte)(i & 0xff);
        int sent = sk_sendto(s2, msg, msg.Length, 0, bound1, 16);
        Check("udp.sendto", sent == msg.Length);

        rset = new byte[32];
        SetBit(rset, s1);
        nr = sk_select(s1 + 1, rset, null, null, MakeTv(1, 0));
        Check("udp.select_ready", nr == 1 && GetBit(rset, s1));

        byte[] rx = new byte[2048];
        byte[] from = new byte[16];
        int flen = 16;
        int got = sk_recvfrom(s1, rx, rx.Length, 0, from, ref flen);
        bool same = got == msg.Length && flen == 16 && from[1] == 2 &&
            from[2] == bound2[2] && from[3] == bound2[3];
        if (same) {
            for (int i = 0; i < got; i++) {
                if (rx[i] != msg[i]) { same = false; break; }
            }
        }
        Check("udp.recvfrom", same);

        rset = new byte[32];
        SetBit(rset, s1);
        nr = sk_select(s1 + 1, rset, null, null, MakeTv(0, 0));
        Check("udp.select_drain", nr == 0);

        sk_close(s1);
        sk_close(s2);
    }

    static void TestTcp()
    {
        int ls = sk_socket(2, 1, 0);
        Check("tcp.socket_listen", ls >= 0);
        if (ls < 0) return;

        int one = 1;
        int sr = sk_setsockopt(ls, 0xffff, 0x0004, ref one, 4);
        int two = 0;
        int olen = 4;
        int gr = sk_getsockopt(ls, 0xffff, 0x0004, ref two, ref olen);
        Check("tcp.sockopt_reuseaddr", sr == 0 && gr == 0 && two != 0 && olen == 4);

        byte[] la = MakeAddr(0);
        bool bindOk = sk_bind(ls, la, 16) == 0;
        byte[] lb = new byte[16];
        int alen = 16;
        bool nameOk = bindOk && sk_getsockname(ls, lb, ref alen) == 0 &&
            alen == 16 && PortOf(lb) > 0;
        bool listenOk = nameOk && sk_listen(ls, 8) == 0;
        Check("tcp.listen", bindOk && nameOk && listenOk);
        if (!listenOk) { sk_close(ls); return; }

        int cs = sk_socket(2, 1, 0);
        Check("tcp.socket_client", cs >= 0);
        if (cs < 0) { sk_close(ls); return; }

        int cr = sk_connect(cs, lb, 16);
        Check("tcp.connect", cr == 0);

        int asfd = -1;
        if (cr == 0) {
            byte[] pa = new byte[16];
            int plen = 16;
            asfd = sk_accept(ls, pa, ref plen);
            Check("tcp.accept", asfd >= 0 && plen == 16 && pa[1] == 2 &&
                PortOf(pa) > 0);
        }

        if (asfd >= 0) {
            byte[] wset = new byte[32];
            SetBit(wset, cs);
            int nw = sk_select(cs + 1, null, wset, null, MakeTv(0, 0));
            Check("tcp.select_write", nw == 1 && GetBit(wset, cs));

            byte[] chunk = new byte[4096];
            byte[] rchunk = new byte[4096];
            int totalSent = 0;
            bool match = true;
            for (int round = 0; round < 8 && match; round++) {
                for (int i = 0; i < chunk.Length; i++) {
                    chunk[i] = (byte)(((round * 4096 + i) * 7) & 0xff);
                }
                int sent = sk_send(cs, chunk, chunk.Length, 0);
                if (sent != chunk.Length) { match = false; break; }
                totalSent += sent;
                int got = 0;
                while (got < chunk.Length) {
                    int n = sk_recv(asfd, rchunk, rchunk.Length, 0);
                    if (n <= 0) { match = false; break; }
                    for (int i = 0; i < n; i++) {
                        if (rchunk[i] != chunk[got + i]) { match = false; break; }
                    }
                    got += n;
                }
            }
            Check("tcp.send", totalSent == 32768);
            Check("tcp.echo_data", match && totalSent == 32768);

            byte[] rep = new byte[2048];
            for (int i = 0; i < rep.Length; i++) rep[i] = (byte)((i * 13 + 5) & 0xff);
            int rsent = sk_send(asfd, rep, rep.Length, 0);
            Check("tcp.reply_send", rsent == rep.Length);

            byte[] rset = new byte[32];
            SetBit(rset, cs);
            int nr = sk_select(cs + 1, rset, null, null, MakeTv(1, 0));
            Check("tcp.select_read", nr == 1 && GetBit(rset, cs));

            byte[] rtmp = new byte[2048];
            int rtotal = 0;
            bool rmatch = true;
            while (rtotal < rep.Length) {
                int rg = sk_recv(cs, rtmp, rtmp.Length, 0);
                if (rg <= 0) { rmatch = false; break; }
                for (int i = 0; i < rg; i++) {
                    if (rtmp[i] != rep[rtotal + i]) { rmatch = false; break; }
                }
                rtotal += rg;
            }
            Check("tcp.reply_recv", rmatch && rtotal == rep.Length);
            sk_close(asfd);
        }

        sk_close(cs);
        sk_close(ls);
    }

    static void Main()
    {
        File.WriteAllText("/mnt/tmp/s588_prog.txt", "start\n");
        Console.WriteLine("S588TEST start");
        TestUdp();
        TestTcp();
        File.AppendAllText("/mnt/tmp/s588_prog.txt", "done\n");
        Console.WriteLine("S588TEST done pass=" + pass + " fail=" + fail);
    }
}
