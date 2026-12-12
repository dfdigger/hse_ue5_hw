# HW1

Расширение Third Person Template в Unreal Engine 5.8: C++-персонаж `AMyCharacter`, Enhanced Input, делегат взаимодействия и спринт с анимацией. Дополнительно реализована выносливость.

## Что сделано

- C++ класс `AMyCharacter` наследует `AHWCharacter` (`ACharacter`)
- Blueprint `BP_ThirdPersonCharacter` использует этот класс как родителя
- Enhanced Input: спринт и взаимодействие, привязка через `BindAction`
- Dynamic multicast delegate `OnInteract` — в Blueprint выводится `Interaction triggered!`
- Спринт повышает `MaxWalkSpeed`, флаг `bIsSprinting` читается в Animation Blueprint
- Выносливость: расход во время спринта, остановка при 0, восстановление в покое, значение на экране

## Управление

| Клавиша | Действие |
| --- | --- |
| WASD | Движение |
| Мышь | Камера |
| Пробел | Прыжок |
| Left Shift | Спринт |
| E | Взаимодействие |

## Запуск

1. Открыть `HW.uproject` в Unreal Engine 5.8.
2. Дождаться компиляции модулей.
3. Открыть карту `Content/ThirdPerson/Lvl_ThirdPerson`.
4. Нажать Play.
