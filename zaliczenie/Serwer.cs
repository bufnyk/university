using System;
using System.IO;
using System.Net;
using System.Text;
using System.Web;
using System.Web.Hosting;

// Lokalny serwer testowy dla jednej strony Web Forms.
public class Zadanie : SimpleWorkerRequest
{
    private readonly byte[] dane;

    public Zadanie(TextWriter writer, byte[] body)
        : base("Default.aspx", "", writer)
    {
        dane = body;
    }

    public override string GetHttpVerbName() { return dane.Length == 0 ? "GET" : "POST"; }
    public override byte[] GetPreloadedEntityBody() { return dane; }
    public override bool IsEntireEntityBodyIsPreloaded() { return true; }
    public override string GetKnownRequestHeader(int index)
    {
        if (index == HeaderContentLength) return dane.Length.ToString();
        if (index == HeaderContentType) return "application/x-www-form-urlencoded";
        return base.GetKnownRequestHeader(index);
    }
}

public class Serwer : MarshalByRefObject
{
    public override object InitializeLifetimeService() { return null; }

    public string Strona(byte[] dane)
    {
        using (StringWriter writer = new StringWriter())
        {
            HttpRuntime.ProcessRequest(new Zadanie(writer, dane));
            return writer.ToString();
        }
    }

    public static void Main()
    {
        string folder = Path.GetFullPath("Miasta") + Path.DirectorySeparatorChar;
        Serwer asp = (Serwer)ApplicationHost.CreateApplicationHost(typeof(Serwer), "/", folder);
        using (HttpListener http = new HttpListener())
        {
            http.Prefixes.Add("http://127.0.0.1:51761/");
            http.Start();
            Console.WriteLine(Environment.MachineName + " - http://127.0.0.1:51761/ (Ctrl+C)");
            while (true)
            {
                HttpListenerContext ctx = http.GetContext();
                using (HttpListenerResponse res = ctx.Response)
                using (MemoryStream body = new MemoryStream())
                {
                    if (ctx.Request.Url.AbsolutePath != "/" && ctx.Request.Url.AbsolutePath != "/Default.aspx")
                    {
                        res.StatusCode = 404;
                        continue;
                    }
                    ctx.Request.InputStream.CopyTo(body);
                    byte[] html = Encoding.UTF8.GetBytes(asp.Strona(body.ToArray()));
                    res.ContentType = "text/html; charset=utf-8";
                    res.OutputStream.Write(html, 0, html.Length);
                }
            }
        }
    }
}
