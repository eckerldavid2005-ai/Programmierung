import numpy as np
import matplotlib.pyplot as plt
import sklearn.linear_model
import sklearn.preprocessing
import sklearn.model_selection

# TODO: führen Sie dieses Skript öfter aus, dabei werden die Lernkurven oft abweichen
# die Auswahl der Messdaten und die Erstellung ist dabei jedes mal Verschieden!

max_poly_degree = 10

size_of_messdaten = 30

x = np.arange(size_of_messdaten)
y = 3.2 * x + 5.7 + np.random.random(size_of_messdaten) * 20 - 10
x = x.reshape((-1, 1))

# Aufteilen in Trainings- und Testdaten:
X_train, X_test, y_train, y_test = sklearn.model_selection.train_test_split(x, y, test_size=0.33)

error_test = []
error_train = []

for dimension in range(1, max_poly_degree):
    # Erweitern der Merkmale mit Hilfe der preprocessing-Bibliothek
    poly_merkmale = sklearn.preprocessing.PolynomialFeatures(degree=dimension, include_bias=False)
    features = poly_merkmale.fit_transform(X_train)
    features_test = poly_merkmale.transform(X_test)

    # Skaler: NUR auf den Trainingsdaten fitten, auf den Testdaten nur transform!
    scaler = sklearn.preprocessing.StandardScaler()
    features = scaler.fit_transform(features)
    features_test = scaler.transform(features_test)

    # Modell erstellen und trainieren (1:1 wie bei der normalen linearen Regression):
    model = sklearn.linear_model.LinearRegression()
    model.fit(features, y_train)

    error_train.append(np.sum((model.predict(features) - y_train) ** 2))
    error_test.append(np.sum((model.predict(features_test) - y_test) ** 2))

plt.plot(range(1, max_poly_degree), error_train, label="Trainings-SSE")
plt.plot(range(1, max_poly_degree), error_test, color="red", label="Test-SSE")
plt.xlabel("Polynomgrad")
plt.ylabel("Summe der quadrierten Fehler (SSE)")
plt.legend()
plt.show()
