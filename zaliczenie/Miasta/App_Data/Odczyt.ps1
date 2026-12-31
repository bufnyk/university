$kopia = Join-Path $env:TEMP ([guid]::NewGuid().ToString() + '.mdb')
try {
    Copy-Item -LiteralPath $plik -Destination $kopia
    $cs = 'Provider=Microsoft.Jet.OLEDB.4.0;OLE DB Services=-2;Data Source=' + $kopia
    $con = New-Object System.Data.OleDb.OleDbConnection $cs
    $da = New-Object System.Data.OleDb.OleDbDataAdapter($sql,$con)
    if ($null -ne $id) {
        $da.SelectCommand.Parameters.Add('id',[System.Data.OleDb.OleDbType]::Integer).Value = $id
    }
    $dt = New-Object System.Data.DataTable 'Wynik'
    [void]$da.Fill($dt)
    $buf = New-Object System.IO.MemoryStream
    $dt.WriteXml($buf,[System.Data.XmlWriteMode]::WriteSchema)
    [Convert]::ToBase64String($buf.ToArray())
} finally {
    if ($da) { $da.Dispose() }
    if ($con) { $con.Dispose() }
    if (Test-Path $kopia) { Remove-Item -LiteralPath $kopia }
}
