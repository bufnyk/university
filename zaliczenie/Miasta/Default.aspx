<%@ Page Language="C#" AutoEventWireup="true"
    CodeFile="Default.aspx.cs" Inherits="_Default" %>
<!DOCTYPE html>
<html lang="pl">
<head runat="server">
    <meta charset="utf-8" />
    <title>Miasta</title>
    <meta name="viewport" content="width=device-width, initial-scale=1" />
    <style>
        body { font: 16px Arial, sans-serif; margin: 24px; color: #202020; }
        h1 { font-size: 23px; }
        label { display: inline-block; width: 130px; }
        select { width: 245px; max-width: 100%; }
        select, input { font: inherit; padding: 4px 8px; }
        select, ::picker(select) { appearance: base-select; }
        ::picker(select) { max-height: 210px; }
        option { padding: 4px; }
        #labelkomunikat { line-height: 1.5; }
    </style>
</head>
<body>
<h1>Miasta i ich współrzędne</h1>
<form id="form1" runat="server">
    <p>
        <asp:Label ID="Label1" runat="server"
            Text="Województwo" AssociatedControlID="DropDownList1" />
        <asp:DropDownList ID="DropDownList1" runat="server"
            AutoPostBack="True"
            OnSelectedIndexChanged="DropDownList1_SelectedIndexChanged" />
    </p>
    <p>
        <asp:Label ID="Label2" runat="server"
            Text="Miasto" AssociatedControlID="DropDownList2" />
        <asp:DropDownList ID="DropDownList2" runat="server"
            onchange="document.getElementById('labelkomunikat').textContent = '';" />
    </p>
    <p>
        <asp:Button ID="Button1" runat="server" Enabled="false"
            Text="Pokaż współrzędne" OnClick="Button1_Click" />
    </p>
    <asp:Label ID="labelkomunikat" runat="server" />
</form>
</body>
</html>
