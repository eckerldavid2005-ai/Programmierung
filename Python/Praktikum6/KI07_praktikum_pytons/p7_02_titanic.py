# einige Imports...
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import sklearn.tree

# Daten aus dem Titanic-Datensatz einlesen
titanic_df = pd.read_csv("p7_titanic.csv")

# leere Daten anpassen
# Achtung, häufiger Fehler: fillna() liefert eine Kopie zurück.
# OHNE Zuweisung wird titanic_df NICHT verändert!
titanic_df["Age"] = titanic_df["Age"].fillna(20)

# Wir übernehmen als Merkmale nur das Geschlecht,
# ob Kind oder Erwachsener, und die gebuchte Klasse
data = pd.DataFrame()
data["Male"] = titanic_df["Sex"] == "male"
data["is_child"] = titanic_df["Age"] < 18
data["Class"] = titanic_df["Pclass"]

# als Zielvariable, ob die jeweilige Person überlebt hat
y = titanic_df["Survived"] == True
x = data

# TODO: Modell DecisionTreeClassifier anlegen (Tiefe 3) und in "model" abspeichern
# TODO: Modell fitten

# Modell ausgeben
# Hinweis: sklearn sortiert die Klassen -> [False, True] = [gestorben, überlebt]
sklearn.tree.plot_tree(model, feature_names=x.columns, filled=True, fontsize=10, class_names=["dead", "survived"])
plt.show()
