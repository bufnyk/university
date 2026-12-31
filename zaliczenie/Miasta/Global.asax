<%@ Application Language="C#" %>
<script runat="server">
    void Application_Start(object sender, EventArgs e)
    {
        Application["Plik"] = Server.MapPath("~/App_Data/Miasta.mdb");
        Application["ConnectStr"] =
            @"Provider=Microsoft.Jet.OLEDB.4.0;Data Source="
            + Application["Plik"];
    }
</script>
