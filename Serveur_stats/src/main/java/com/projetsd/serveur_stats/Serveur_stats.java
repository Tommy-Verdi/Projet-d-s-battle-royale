package com.projetsd.serveur_stats;

import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.net.ServerSocket;
import java.net.Socket;
import java.sql.SQLException;
import java.util.List;

/**
 * class Main
 */
public class Serveur_stats {

    public static void main(String[] args) throws IOException, SQLException, ClassNotFoundException {
        RequetesDB DB = new RequetesDB();
        List<Utilisateur> utilisateurs = DB.getUtilisateurs();
        Utilisateur currentUser = utilisateurs.get(0);
        ServerSocket serverSocket = null;
        Socket socket = null;
        int type_requete = -1;
        // création d'une socket liée au port 7777
        try {
            serverSocket = new ServerSocket(7777);
            socket = serverSocket.accept();
        } catch (IOException e) {
            System.exit(1);
        }
        // tableau de 4 octets qui contiendra les données reçues
        try {
            ObjectInputStream input = new ObjectInputStream(socket.getInputStream());
            type_requete = (int) input.readObject();
        } catch (IOException | ClassNotFoundException e) {
            System.exit(1);
        }
        switch (type_requete) {
            case 0 -> {
                // FIN
                serverSocket.close();
                System.exit(2);
            }
            case 1 -> {
                // CAS LOGIN USER
                try {
                    boolean existe = false;
                    ObjectInputStream input = new ObjectInputStream(socket.getInputStream());
                    String username = (String) input.readObject();
                    Object[] utilisateurs_array = utilisateurs.toArray();
                    for (int i=0 ; i<utilisateurs.size(); i++){
                        currentUser = (Utilisateur)utilisateurs_array[i];
                        if (currentUser.getUsername().equals(username)) {
                            existe = true;
                            break;
                        }
                    }
                    if (existe) {
                        Utilisateur utilisateur = new Utilisateur(utilisateurs.size()+1, username);
                        utilisateurs.add(utilisateur);
                        DB.insertUtilisateur(utilisateur);
                    }

                } catch (IOException | ClassNotFoundException e) {
                    System.exit(1);
                }
            }
            case 2 -> {
                // CAS AFFICHER SCORE
                ObjectOutputStream output = new ObjectOutputStream(socket.getOutputStream());
                output.writeInt(currentUser.getScore());
                output.writeInt(currentUser.getNbvictoires());
                output.writeInt(currentUser.getNbdefaites());
            }
            case 3 -> {
                // CAS REGISTER SCORE
                ObjectInputStream input = new ObjectInputStream(socket.getInputStream());
                boolean status = (boolean) input.readObject();
                DB.registerScore(currentUser, status);
            }
            case 4 -> {
                // CAS TABLEAU SCORE
                DB.getScoreTable(socket);
            }
        }

    }
}
