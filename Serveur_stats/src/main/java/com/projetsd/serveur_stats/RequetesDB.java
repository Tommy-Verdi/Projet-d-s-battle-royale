package com.projetsd.serveur_stats;

import java.io.IOException;
import java.io.ObjectOutputStream;
import java.net.Socket;
import java.sql.*;
import java.util.ArrayList;
import java.util.List;


/**
 * class RequetesDB
 * contient toutes les fonctions de requetes sur la base de données
 */
public class RequetesDB {
    private final Connection connection;

    public RequetesDB() throws SQLException {
        connection = DBconnexion.getConnection();
    }

    /**
     * création d'un nouvel utilisateur dans la BDD
     * @param utilisateur utilisateur
     * @return errors (hopefully nothing)
     */
    public int insertUtilisateur(Utilisateur utilisateur) {
        try {
            String sql = "INSERT INTO Utilisateurs (username) VALUES(?,?)";
            PreparedStatement stmt = connection.prepareStatement(sql);
            stmt.setInt(1, utilisateur.getId());
            stmt.setString(2, utilisateur.getUsername());
            stmt.executeUpdate();
            return 1;

        } catch (SQLException e) {
            return 0;
        }

    }

    /**
     * Select/read Utilisateurs
     * @return liste des utilisateurs
     */
    public List<Utilisateur> getUtilisateurs() {
        List<Utilisateur> utilisateurs = new ArrayList<>();

        try {
            String sql = "SELECT * FROM Utilisateurs";
            PreparedStatement stmt = connection.prepareStatement(sql);

            ResultSet rs = stmt.executeQuery();
            while (rs.next()) {
                int id = rs.getInt("id");
                String username = rs.getString("username");

                utilisateurs.add(new Utilisateur(id, username));

            }

        } catch (SQLException e) {
            e.printStackTrace();
        }
        return utilisateurs;
    }

    /**
     * enregistre un score dans la BDD
     * @param utilisateur concerné
     * @param status victoire ou defaite
     * @return errors (hopefully nothing)
     */
    public int registerScore(Utilisateur utilisateur, boolean status) {
        try {
            utilisateur.registerScore(status);
            String sql = "UPDATE Utilisateurs SET nbvictoires=?, nbdefaites=?  WHERE id=?";
            PreparedStatement stmt = connection.prepareStatement(sql);
            stmt.setInt(1, utilisateur.getNbvictoires());
            stmt.setInt(2, utilisateur.getNbdefaites());
            stmt.setInt(3, utilisateur.getId());
            stmt.executeUpdate();
            return 1;

        } catch (SQLException e) {
            return 0;
        }

    }

    public void getScoreTable(Socket socket) throws SQLException, IOException {
        String QUERY = "SELECT * from Utilisateurs;";
        Statement stmt = connection.createStatement();
        ResultSet rs = stmt.executeQuery(QUERY);
        ObjectOutputStream output = new ObjectOutputStream(socket.getOutputStream());
        byte[] byteArray = new byte[25];
        while(rs.next()){
            //Display values
            output.writeInt(rs.getInt("id"));
            String username = rs.getString("username");
            byteArray = username.getBytes();
            output.write(byteArray);
            output.writeInt(rs.getInt("nbvictoires") - rs.getInt("nbdefaites"));
            output.writeInt(rs.getInt("nbvictoires"));
            output.writeInt(rs.getInt("nbdefaites"));
        }
        char end = '\0';
        byteArray[0] = (byte)end;
        output.write(byteArray); // signal end of stream
        output.flush();
        output.close();
        rs.close();
        stmt.close();
    }

}
