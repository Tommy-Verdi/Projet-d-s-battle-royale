package com.projetsd.serveur_stats;

/**
 * class Utilisateur
 */
public class Utilisateur {

    int id;
    String username;
    int nbvictoires;
    int nbdefaites;

    /**
     * Constructeur
     * @param id id de l'utilisateur
     * @param username de l'utilisateur
     */
    public Utilisateur(int id, String username) {
        this.id = id;
        this.username = username;
    }

    /**
     * @return liste des scores de cet utilisateur
     */
    public int getScore() {
        // TO DO
        return this.nbvictoires - this.nbdefaites;
    }

    public int getNbvictoires() {
        return this.nbvictoires;
    }

    public int getNbdefaites() {
        return this.nbdefaites;
    }

    public void registerScore(boolean status){
        if (status) {
            this.nbvictoires += 1;
        }
        else {
            this.nbdefaites +=1;
        }
    }

    /**
     * @return id
     */
    public int getId() {
        return this.id;
    }

    /**
     * @return username
     */
    public String getUsername() {
        return this.username;
    }
}