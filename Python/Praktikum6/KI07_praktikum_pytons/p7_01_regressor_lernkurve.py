import numpy as np
import matplotlib.pyplot as plt
import sklearn.tree
import sklearn.model_selection
import time

# Erstellen einer mit Zufall angereicherten Parabel
x = np.arange(-10, 10, 0.3)
y = 2*x**2+10+ np.random.random(len(x))*20
x = x.reshape(-1,1)


# plot einstellen
my_fig, my_ax = plt.subplots()
mein_plot, = my_ax.plot(x,y, "*", color='red')
my_ax.scatter(x,y)
my_ax.set_autoscaley_on(True)
my_fig.show()
my_fig.canvas.draw()
my_fig.canvas.flush_events()

# plot Hilfsfunktion
def mein_plotter(x, y):
    mein_plot.set_xdata(x)
    mein_plot.set_ydata(y)
    my_ax.relim()
    my_ax.autoscale_view()
    my_fig.show()
    my_fig.canvas.draw()
    my_fig.canvas.flush_events()


# Aufteilen in Trainingsdaten und Evaluierungs-Daten (Test-Daten)
X_train, X_test, y_train, y_test = sklearn.model_selection.train_test_split(x, y, test_size=0.33)

my_ax.scatter(X_train,y_train, color="yellow")

# Lernkurve über die maximale Tiefe des Entscheidungsbaums
error_train = []
error_test = []

# Tiefe des Entscheidungsbaums von 1 - 9 durchprobieren
depth_values = range(1,10)

for depth in depth_values:
    # TODO: hier das Modell (model) als DecisionTreeRegressor mit der Tiefe depth anlegen
    # TODO: und mit .fit(X_train, y_train) trainieren

    y_predict_train = model.predict(X_train)
    y_predict_test = model.predict(X_test)

    train_error = np.sum((y_predict_train-y_train)**2)
    test_error = np.sum((y_predict_test-y_test)**2)

    mein_plotter(x, model.predict(x))
    error_train.append(train_error)
    error_test.append(test_error)
    time.sleep(0.5)


# Lernkurve ausgeben
fig, ax = plt.subplots()
ax.plot(depth_values, error_train, label="Trainingsfehler")
ax.plot(depth_values, error_test, color="red", label="Testfehler")
ax.set_xlabel("maximale Tiefe (max_depth)")
ax.set_ylabel("Fehler (SSE)")
ax.legend()
fig.show()

# auf eine Taste warten
input()
