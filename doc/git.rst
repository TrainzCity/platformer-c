============
Сайт проекта
============

**https://github.com/alex-chaplygin/platformer-c**

Настройка git
=============

Для начала работы:
::
   
	git clone https://github.com/alex-chaplygin/platformer-c

Настройка удалённого репозитория
::

	git remote set-url origin git@github.com:alex-chaplygin/platformer-c.git

Чтобы проверить правильность параметров предыдущего пункта:
::
   
	git remote -v

Там должны быть строчки:
::

   origin	git@github.com:alex-chaplygin/platformer-c.git (fetch)
   origin	git@github.com:alex-chaplygin/platformer-c.git (push)

Настройка профиля:
::
   
	git config --global user.name "ВАШЕ ИМЯ НА GITHUB"
	git config --global user.email "ВАША ПОЧТА"
	
Настройка ядра git:
::
   
	git config --system core.autocrlf input
	git config core.repositoryformatversion 0
	git config core.filemode true
	git config core.bare false
	git config core.logallrefupdates true

Порядок работы
==============

0. Удаляем свою старую ветку (если уже была работа с ветками)
::
   
   git checkout master
   git branch -D <имя ветки где работали раньше>
   git push origin --delete <имя ветки где работали раньше>

1. Смотрим задание на сайте проекта в разделе Issues

2. Синхронизировать удаленное хранилище и локальное
::
   
   git pull origin main

3. Создаем ветку с именем модуля с которым работаем и переходим в нее
::
   
   git checkout -b <имя модуля с которым будет работа>

Например, работаем с модулем engine/object.
::

   git checkout -b engine/object

Например, работаем с модулем spider.
::

   git checkout -b game/spider
   
4. Работаем в своей ветке, делаем задачу, тщательно тестируем

5. Фиксация изменений

выполняем для каждого измененного файла
::
   
   git add имя_файла
   git commit -m "Краткое сообщение что было сделано"

6. Загрузить ветку на удаленный репозиторий
::
   
   git push origin <имя ветки>

Как заменить коммит в ветке
===========================

В случае ошибок или исправления замечаний, заменяем коммит в своей ветке, чтобы не делать лишних коммитов.

1. Смотрим в какой ветке репозиторий
::

   git status

2. Переходим в свою ветку (если не находимся в нужной)
::

   git checkout <имя рабочей ветки>

3. Откат на один коммит назад, чтобы все файлы из коммита попали в индекс
::

   git reset --soft HEAD~1

4. Делаем все исправления, добавляем файлы если нужно

5. Смотрим какие файлы попадут в коммит, если надо добавляем еще
::

   git status
   git add <файл>

5. Выполняем новую фиксацию
::

   git commit -m "<Сообщение >"

6. Заменяем ветку в удаленном репозитории
::

   git push -f origin <имя ветки>
