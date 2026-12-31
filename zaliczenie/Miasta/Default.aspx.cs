using System;
using System.Data;
using System.Data.OleDb;
using System.Web.UI;

public partial class _Default : Page
{
    protected void Page_Load(object sender, EventArgs e)
    {
        if (!Page.IsPostBack)
        {
            OdswiezMiasta();
            if (DropDownList1.Items.Count > 0)
                Miasta();
        }
    }

    protected void DropDownList1_SelectedIndexChanged(
        object sender, EventArgs e)
    {
        Miasta();
    }

    private DataTable Pobierz(string sql, int? id = null)
    {
        string cs = Application["ConnectStr"].ToString();
        if (Type.GetType("Mono.Runtime") != null)
            return AccessWsl.Pobierz((string)Application["Plik"], sql, id);

        using (OleDbConnection con = new OleDbConnection(cs))
        using (OleDbDataAdapter da = new OleDbDataAdapter(sql, con))
        {
            if (id.HasValue)
                da.SelectCommand.Parameters.Add("id", OleDbType.Integer).Value = id.Value;
            DataTable dt = new DataTable();
            da.Fill(dt);
            return dt;
        }
    }

    private void OdswiezMiasta()
    {
        DropDownList1.Items.Clear();
        try
        {
            string sql = "SELECT * FROM Wojewodztwa ORDER BY Wojewodztwo";
            DataTable dt = Pobierz(sql);
            DropDownList1.DataSource = dt;
            DropDownList1.DataTextField = "Wojewodztwo";
            DropDownList1.DataValueField = "ID";
            DropDownList1.DataBind();
            if (dt.Rows.Count == 0)
                labelkomunikat.Text = "Brak województw.";
        }
        catch (Exception ex)
        {
            BladBazy(ex);
        }
    }

    private void Miasta()
    {
        labelkomunikat.Text = "";
        DropDownList2.Items.Clear();
        Button1.Enabled = false;

        int idWoj;
        if (!int.TryParse(DropDownList1.SelectedValue, out idWoj))
        {
            labelkomunikat.Text = "Wybierz województwo.";
            return;
        }

        try
        {
            string sql = "SELECT * FROM Miasta WHERE id_woj = ? ORDER BY Miasto";
            DataTable dt = Pobierz(sql, idWoj);
            if (dt.Rows.Count == 0)
            {
                labelkomunikat.Text = "Brak miast.";
                return;
            }

            DropDownList2.DataSource = dt;
            DropDownList2.DataTextField = "Miasto";
            DropDownList2.DataValueField = "ID";
            DropDownList2.DataBind();
            Button1.Enabled = true;
        }
        catch (Exception ex)
        {
            BladBazy(ex);
        }
    }

    private void BladBazy(Exception ex)
    {
        DropDownList2.Items.Clear();
        Button1.Enabled = false;
        labelkomunikat.Text = "Błąd komunikacji z bazą danych.";
        System.Diagnostics.Debug.WriteLine(ex.Message);
    }

    protected void Button1_Click(object sender, EventArgs e)
    {
        labelkomunikat.Text = "";
        int id;
        if (!int.TryParse(DropDownList2.SelectedValue, out id))
        {
            labelkomunikat.Text = "Wybierz miasto.";
            Button1.Enabled = false;
            return;
        }

        try
        {
            string sql = "SELECT * FROM Miasta WHERE ID = ?";
            DataTable dt = Pobierz(sql, id);
            if (dt.Rows.Count == 0)
            {
                labelkomunikat.Text = "Nie znaleziono miasta.";
                Button1.Enabled = false;
                return;
            }

            DataRow r = dt.Rows[0];
            // W tej bazie nazwy pól są zamienione.
            string dlugosc = r["Szer"].ToString();
            string szerokosc = r["Dl"].ToString();
            labelkomunikat.Text =
                "Miasto: " + Server.HtmlEncode(r["Miasto"].ToString()) +
                "<br />Długość geograficzna: " + Server.HtmlEncode(dlugosc) +
                "<br />Szerokość geograficzna: " + Server.HtmlEncode(szerokosc);
        }
        catch (Exception ex)
        {
            BladBazy(ex);
        }
    }
}
