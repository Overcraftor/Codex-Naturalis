#include "GameFactory.h"

#include <fstream>

#include "Types.h"
#include "cards/Carte.h"
#include "cards/Face.h"
#include <nlohmann/json.hpp>

#include "scoring/RegleDePoints.h"
using nlohmann::json;
#include "scoring/Objectif.h"

static Coin creerCoin(const PositionCoin pos, const std::string& value) {
    if (value == "INVISIBLE") return {pos, false};
    if (value == "VIDE")      return {pos, true};

    if (value == "CHAMPIGNON") return {pos, true, Resource::CHAMPIGNON, std::nullopt};
    if (value == "VEGETAL")    return {pos, true, Resource::VEGETAL, std::nullopt};
    if (value == "ANIMAL")     return {pos, true, Resource::ANIMAL, std::nullopt};
    if (value == "INSECTE")    return {pos, true, Resource::INSECTE, std::nullopt};

    if (value == "PLUME")     return {pos, true, std::nullopt, Object::PLUME};
    if (value == "ENCRIER")   return {pos, true, std::nullopt, Object::ENCRIER};
    if (value == "PARCHEMIN") return {pos, true, std::nullopt, Object::PARCHEMIN};

    return {pos, false};
}

static Resource stringToResource(const std::string& value)
{
    if (value == "CHAMPIGNON") return Resource::CHAMPIGNON;
    if (value == "VEGETAL") return Resource::VEGETAL;
    if (value == "ANIMAL") return Resource::ANIMAL;
    if (value == "INSECTE") return Resource::INSECTE;
    if (value == "AUCUNE") return Resource::AUCUNE;
    throw std::invalid_argument("Ressource inconnue : " + value);
}

static Object stringToObjet(const std::string& str) {
    if (str == "PLUME") return Object::PLUME;
    if (str == "ENCRIER") return Object::ENCRIER;
    if (str == "PARCHEMIN") return Object::PARCHEMIN;
    throw std::invalid_argument("Objet inconnu : " + str);
}

std::vector<const CartePiochable*> GameFactory::genererCartesRessources()
{
    std::vector<const CartePiochable*> cartes;
    cartes.reserve(40);

    std::ifstream file(CARTES_RESSOURCES_FILE);
    if (!file.is_open())
        throw std::runtime_error("Impossible de trouver le fichier des cartes ressources");
    json data = json::parse(file);

    // VERSO (4 coins vide pour toutes les cartes)
    const std::array<Coin, 4> coinsVerso = {
        Coin(PositionCoin::HG, true),
        Coin(PositionCoin::HD, true),
        Coin(PositionCoin::BG, true),
        Coin(PositionCoin::BD, true)
    };

    for (const auto& item : data)
    {
        const int id = item["id"];
        const Resource regne = stringToResource(item["regne"]);

        // recto
        const std::array<Coin, 4> coinsRecto = {
            creerCoin(PositionCoin::HG, item["recto"]["HG"]),
            creerCoin(PositionCoin::HD, item["recto"]["HD"]),
            creerCoin(PositionCoin::BG, item["recto"]["BG"]),
            creerCoin(PositionCoin::BD, item["recto"]["BD"])
        };

        RegleDePoints* regle = nullptr;
        if (item.contains("points") && item["points"] > 0)
            regle = new PointsFixes(item["points"]);

        Face* recto = new Face(coinsRecto, {}, {}, regle);
        Face* verso = new Face(coinsVerso, {regne}, {});

        cartes.push_back(new CarteRessource(id, recto, verso, regne));
    }

    return cartes;
}

std::vector<const CartePiochable*> GameFactory::genererCartesDorures()
{
    std::vector<const CartePiochable*> cartes;
    cartes.reserve(40);

    std::ifstream file(CARTES_DORURES_FILE);
    if (!file.is_open())
        throw std::runtime_error("Impossible de trouver le fichier des cartes dorures");
    json data = json::parse(file);

    // VERSO (4 coins vide pour toutes les cartes)
    const std::array<Coin, 4> coinsVerso = {
        Coin(PositionCoin::HG, true),
        Coin(PositionCoin::HD, true),
        Coin(PositionCoin::BG, true),
        Coin(PositionCoin::BD, true)
    };

    for (const auto& item : data)
    {
        const int id = item["id"];
        const Resource regne = stringToResource(item["regne"]);

        // recto
        const std::array<Coin, 4> coinsRecto = {
            creerCoin(PositionCoin::HG, item["recto"]["HG"]),
            creerCoin(PositionCoin::HD, item["recto"]["HD"]),
            creerCoin(PositionCoin::BG, item["recto"]["BG"]),
            creerCoin(PositionCoin::BD, item["recto"]["BD"])
        };

        // cost
        std::vector<Resource> coutRecto;
        if (item.contains("cout"))
        {
            for (const auto& [resource, quantity] : item["cout"].items())
            {
                Resource r = stringToResource(resource);
                for (int i = 0; i < quantity; ++i) {
                    coutRecto.push_back(r);
                }
            }
        }

        // points
        RegleDePoints* regle = nullptr;
        if (item.contains("points"))
        {
            std::string type = item["points"]["type"];
            int val = item["points"]["valeur"];

            if (type=="FIXE")
            {
                regle = new PointsFixes(val);
            } else if (type=="PAR_OBJET")
            {
                Object object = stringToObjet(item["points"]["objet"]);
                regle = new PointsParObjet(val, object);
            } else if (type=="PAR_COIN")
            {
                regle = new PointsParCoinRecouvert(val);
            }
        }

        Face* recto = new Face(coinsRecto, {}, coutRecto, regle);
        Face* verso = new Face(coinsVerso, {regne}, {});

        cartes.push_back(new CarteDorure(id, recto, verso, regne));    
    }

    return cartes;
}

std::vector<const CarteDepart*> GameFactory::genererCartesDepart()
{
    std::vector<const CarteDepart*> cartes;
    cartes.reserve(6);

    std::ifstream file(CARTES_DEPART_FILE);
    if (!file.is_open())
        throw std::runtime_error("Erreur : Impossible de trouver assets/cartes_depart.json");
    json data = json::parse(file);

    for (const auto& item : data) {
        const int id = item["id"];

        std::array<Coin, 4> coinsRecto = {
            creerCoin(PositionCoin::HG, item["recto"]["HG"]),
            creerCoin(PositionCoin::HD, item["recto"]["HD"]),
            creerCoin(PositionCoin::BG, item["recto"]["BG"]),
            creerCoin(PositionCoin::BD, item["recto"]["BD"])
        };
        Face* recto = new Face(coinsRecto, {}, {}, nullptr);

        std::array<Coin, 4> coinsVerso = {
            creerCoin(PositionCoin::HG, item["verso"]["HG"]),
            creerCoin(PositionCoin::HD, item["verso"]["HD"]),
            creerCoin(PositionCoin::BG, item["verso"]["BG"]),
            creerCoin(PositionCoin::BD, item["verso"]["BD"])
        };

        std::vector<Resource> centreVerso;
        if (item["verso"].contains("centre")) {
            for (const auto& resString : item["verso"]["centre"]) {
                centreVerso.push_back(stringToResource(resString.get<std::string>()));
            }
        }

        Face* verso = new Face(coinsVerso, centreVerso, {}, nullptr);

        cartes.push_back(new CarteDepart(id, recto, verso));
    }

    return cartes;
}

std::vector<const Objectif*> GameFactory::genererObjectifs()
{
    std::vector<const Objectif*> objectifs;
    objectifs.reserve(16);

    std::ifstream file(CARTES_OBJECTIFS_FILE);
    if (!file.is_open())
        throw std::runtime_error("Impossible de trouver le fichier des objectifs");
    json data = json::parse(file);

    for (const auto& item : data)
    {
        const int id = item["id"];
        const std::string type = item["type"];
        const int points = item["points"];

        if (type == "RESSOURCES")
        {
            objectifs.push_back(new ObjectifRessources(
                id, points, stringToResource(item["ressource"]), item["quantite"].get<int>()));
        }
        else if (type == "OBJETS")
        {
            std::vector<Object> objets;
            for (const auto& o : item["objets"])
                objets.push_back(stringToObjet(o));
            objectifs.push_back(new ObjectifObjets(id, points, objets));
        }
        else if (type == "MOTIF")
        {
            std::vector<std::pair<int, int>> positions;
            std::vector<Resource> regnes;
            for (const auto& c : item["cases"])
            {
                positions.emplace_back(c["dx"].get<int>(), c["dy"].get<int>());
                regnes.push_back(stringToResource(c["regne"]));
            }
            objectifs.push_back(new ObjectifMotif(id, points, positions, regnes));
        }
        else
        {
            throw std::invalid_argument("Type d'objectif inconnu : " + type);
        }
    }

    return objectifs;
}

void GameFactory::liberer(const std::vector<const CartePiochable*>& cartes)
{
    for (const CartePiochable* carte : cartes)
        delete carte;
}

void GameFactory::liberer(const std::vector<const CarteDepart*>& cartes)
{
    for (const CarteDepart* carte : cartes)
        delete carte;
}

void GameFactory::liberer(const std::vector<const Objectif*>& objectifs)
{
    for (const Objectif* objectif : objectifs)
        delete objectif;
}