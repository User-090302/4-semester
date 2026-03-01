#======================================
#============= TENSORFLOW =============
#======================================

import tensorflow as tf
from tensorflow.keras import layers, models
from tensorflow.keras.layers import Conv2D, MaxPooling2D, Flatten,  Dense, Dropout
from tensorflow.keras.models import load_model
from tensorflow.keras.datasets import cifar100
from tensorflow.keras.preprocessing import image

#=====================================
#============= ОСТАЛЬНЫЕ =============
#=====================================

import json
import matplotlib.pyplot as plt
import numpy as np

#====================================
#=========== Класс модели ===========
#====================================


class MainNet:
	def __init__(self, status):
		self.status = status
		self.NUM_EPHS = 5   # Количество эпох
		self.BASI     = 64  # Размеры минипакета 
		self.CLASSIFICS_LIST = [
		    "яблоко", "аквариумная рыбка", "малыш", "медведь", "бобер", "кровать", "пчела", "жук", "велосипед", "бутылка",
		    "чаша", "мальчик", "мост", "автобус", "бабочка", "верблюд", "банка", "замок", "гусеница", "крупный рогатый скот",
		    "стул", "шимпанзе", "часы", "облако", "таракан", "диван", "краб", "крокодил", "чашка", "динозавр",
		    'dolphin','elephant','flatfish','forest','fox','girl','hamster','house','kangaroo','computer_keyboard',
		    "лампа", "газонокосилка", "леопард", "лев", "ящерица", "лобстер", "человек", "кленовое дерево", "мотоцикл", "гора",
		    'mouse','mushroom','oak_tree','orange','orchid','otter','palm_tree','pear','pickup_truck','pine_tree',
		    "равнина", "тарелка", "мак", "дикобраз", "опоссум", "кролик", "енот", "луч", "дорога", "ракета",
		    "роза", "море", "тюлень", "акула", "землеройка", "скунс", "небоскреб", "улитка", "змея", "паук",
		    'squirrel','streetcar','sunflower','sweet_pepper','table','tank','telephone','television','tiger','tractor',
		    "поезд", "форель", "тюльпан", "черепаха", "шкаф", "кит", "ивовое дерево", "волк", "женщина", "червяк"
		]
		match status:
			case "noTrain":
				print("=========== Создрание языковой модели ===========")
				self.__loadDataset__()
				print("===========      Генерация модели    ===========")
				self.__genModel__()
				print("===========      Начало обучения     ===========")
				self.__trainModel__()
				print("===========	    Модель обучена      ===========")

			case "inference": 
				while True:
					ch = input("Введите путь к модели:")
					try: 
						self.__loadModel__(ch)
						print("Модель загружена")
						break
					except Exception:
						print("Модель не  удалось загрузить. Пожалуйста, попробуйте снова")
						continue
				while True:
					ch1 = input("Введите путь к изо:")
					try: 
						self.__loadPhoto__(ch1)
						break
					except Exception:
						print("Модель не  удалось загрузить. Пожалуйста, попробуйте снова")
						continue
					self.__predictModel__()

	def __loadDataset__(self): 
		#=========== Загрузка датасета     ===========
		
		(self.xTr, self.yTr),(self.xTe, self.yTe) = cifar100.load_data()
		
		#=========== Нормализация Датасета ===========
		
		self.xTr = self.xTr.astype('float32') / 255.0
		
		self.xTe = self.xTe.astype('float32') / 255.0
		#=========== One-hot для классификации по softmax
		
		self.yTr = tf.keras.utils.to_categorical(self.yTr, 100)
		
		self.yTe = tf.keras.utils.to_categorical(self.yTe, 100)

	def __loadModel__(self, path):
		#=========== загрузка модели ===========
		self.model = load_model(path)
		self.model.summary()

	def __genModel__(self):
		# =========== Создание нейронки ===========
		# Тут многослойка на основе нескольких слоев - Conv2D(32, (3,3)...) - поиск по 32 признакам фильтров в картинках, слоено используется с Maxpooling
		# Maxpooling2d((2,2)) - слой для уменьшения изо вдвое, чтобы выделить главное
		# Flatten - Для слоя dense превращает 2D изо в вектор 1D
		# Dense(64, relu) - Уже полносвязнвый слой для обобщения признаков
		# Dropout(0.5) - Для предотвращения переобучения вырубает половину нейронов в сети
		# Dense(10, softmax) - итоговой слой для финального предсказания
		self.model = models.Sequential([
			# Слой 32 фильтра
			Conv2D(32,   (3,3), activation="relu", input_shape=(32,32,3)),
			MaxPooling2D((2,2)),
			

			# Слой 64 фильтра
			Conv2D(64,   (3,3), activation="relu"),
			MaxPooling2D((2,2)),

			# Слой 128 фильтра + превращение изо в вектор
			Conv2D(128,  (3,3), activation="relu"),
			Flatten(),

			#Полносвязный + деактивация половины нейронов
			Dense(256,          activation="relu"),
			Dropout(0.5),

			#Выходной слой
			Dense(100,          activation="softmax")

			])
		
		# =========== Компиляция Модели ===========
		self.model.compile(
			optimizer = "adam",                     # оптипизация adam для более плавного градиентного спуска
			loss      = "categorical_crossentropy", # функция потерь для многоклассовой классификации
			metrics   = ["accuracy"]                 # Декорация, чисто чтобы видеть прогресс обучения
			)
	
	def __predictModel__(self):
		prediction = self.model.predict(self.image)
		print(f"Классификация: {self.CLASSIFICS_LIST[np.argmax(prediction)]}")
		print(f"Уверенность в классе: {np.max(prediction)}")

	def __trainModel__(self):
		#=========== тренировка модели ===========
		self.trModel = self.model.fit(
				self.xTr, self.yTr,               # Датасеты
				epochs          =  self.NUM_EPHS, # Количество эпох
				batch_size      =  self.BASI,     # размер минимакета
				validation_data = (  # Валидация остального датасета для проверки точности обучения
						self.xTe,
						self.yTe
					)
			)
		print(f"Точность модели: {self.trModel.history['accuracy'][-1] * 100:.2f}%")
		ch = input("Модель более-менее обучена, показать график обучения?(Y,N)")
		if  "y"in ch.lower(): self.__loadGraphic__()
		#=========== Сохранение модели ===========
		
		ch1 = input("Сохранить модель?(Y,N)")
		if "y" in ch1.lower(): 
			self.model.save("model.keras")
			print("модель сохранена в model.keras")

		self.model.summary()

	def __loadPhoto__(self, path):
		#=========== Сжате изображения для размера 32 на 32  ===========
		img = image.load_img(path, target_size=(32,32))
		
		#=========== Преобразование в вектор                 ===========
		self.image = image.img_to_array(img)
		self.image = self.image / 255.0
		self.image = np.expand_dims(self.image, axis=0)

	def __loadGraphic__(self):
			#============ X,Y плоскости     ===========
			plt.plot(self.trModel.history["accuracy"],     label="train") # X координата
			plt.plot(self.trModel.history["val_accuracy"], label="var"  ) # Y координата

			#=========== Построение графика ===========
			plt.legend()
			plt.show()






if __name__ == '__main__':
	print("Нейросеть. \n 	Выполнил: студент ИСТ-2А \n Чулков А.П")
	__ = input("У вас есть модель?(Y,N)")
	if 'y' in __.lower():
		MainNet("inference")
	else:
		MainNet('noTrain')