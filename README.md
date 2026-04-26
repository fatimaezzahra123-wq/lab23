# LAB 23 — JNI + Protection Anti-Debug

##  Objectif

Ce laboratoire a pour objectif d’ajouter une couche de sécurité dans une application Android en utilisant le **code natif C++ (JNI)**.

L’application est capable de détecter :
---

##  Concepts abordés

* JNI (Java Native Interface)
* Android NDK
* CMake
* Détection anti-debug
* Analyse mémoire (`/proc/self/maps`)
* Journalisation avec Logcat

## Fonctionnement

L’application suit ce flux :

```text
Java → JNI → C++ → Vérification sécurité → Résultat → Java
```

---

##  Comportement de l’application

### Cas normal

* Etat sécurité : OK
* Fonctions JNI actives

### Cas suspect

* Message d’alerte affiché
* Fonctions natives désactivées

---

## 🖼️ Résultat de l’application

![Résultat LAB23](images/image.png)

---


## ✅ Bonnes pratiques

* Combiner plusieurs contrôles
* Ne pas provoquer de crash brutal
* Garder une API JNI simple
* Séparer code métier et sécurité

---

## Conclusion

Ce laboratoire montre comment intégrer une logique de sécurité native dans une application Android.Il met en évidence l ntérêt du C++ pour protéger certaines parties sensibles, tout en gardant le contrôle de l’application côté Java.

---

## Réalisee par

Fatimaezzahra Ennassiri
