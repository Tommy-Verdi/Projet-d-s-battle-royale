/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package com.projetsd.serveur_stats;

import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.SQLException;

/**
 * Classe de connexion à la base de données SQLite.
 * utilise le driver JDBC pour se connecter à la base de données.
 */
public class DBconnexion {
    public static Connection getConnection() throws SQLException {
        String url = "jdbc:sqlite:stats.db";
        String user = "admin";
        String password = "admin";

        return DriverManager.getConnection(url, user, password);
    }
}
