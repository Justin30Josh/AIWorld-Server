new MySQL:Database;

bool:ConnectDatabase()
{
    Database = mysql_connect(
        MYSQL_HOST,
        MYSQL_USER,
        MYSQL_PASSWORD,
        MYSQL_DATABASE
    );

    if (Database == MYSQL_INVALID_HANDLE || mysql_errno(Database) != 0)
    {
        print("[DATABASE] Connection failed!");
        return false;
    }

    print("[DATABASE] Successfully connected to AIWorld!");

    return true;
}

DisconnectDatabase()
{
    if (Database != MYSQL_INVALID_HANDLE)
    {
        mysql_close(Database);
    }
}
