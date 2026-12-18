# Лабораторная работа № 2. Автомастерская

Консольное приложение на C++14 для записи автомобилей, расчёта сметы, резервирования деталей, ремонта, оплаты и выдачи машины. Заказы и склад хранятся в памяти до выхода. При запуске доступны один пост, один механик и демонстрационный запас фильтров и колодок. Цена указана в целых рублях. Дни задаются порядковыми номерами, интервалы записи — целыми часами.

## Сборка и запуск

Нужны CMake 3.15 или новее и компилятор C++14. Выполните команды из папки `lab2`.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure --no-tests=error
```

На Linux запустите `./build/Workshop`. На Windows с генератором Visual Studio запустите `.\build\Release\Workshop.exe`. Из Releases можно скачать `workshop-windows-x64.zip`, распаковать архив и открыть `Workshop.exe` без IDE.

### Пример работы в меню

1. Выберите **Записать автомобиль**. Для примера подойдут клиент Анна с телефоном `1234567`, бюджетом `5000` и согласием `1`, автомобиль `A1` модели `Ford` 2020 года с пробегом `10000` и массой `1500`. Жалоба — «Замена масла». Пример показаний осмотра — `220 5 90 1 6 5`. Укажите день `1` и время с `9` до `11`.
2. Для заказа №1 выберите **Добавить услугу**, затем **масло**. Зарезервируйте одну деталь `FILTER`. Смета составит 1500 руб.
3. Согласуйте смету, начните ремонт в день `1`, затем завершите его. Укажите день `1`, пробег `10000`, выполненную работу и показания итогового осмотра.
4. Примите оплату 1500 руб. и выдайте автомобиль. Отчёт за день `1` покажет завершённый заказ и оплату.

Смета должна укладываться в бюджет и длительность записи. Запись не может пересекать обед механика с 13:00 до 14:00. Работа начинается на свободном исправном подъёмнике, заканчивается после безопасного осмотра, а выдача доступна после полной оплаты.

## Устройство программы

`src/main.cpp` запускает меню. `src/Console.cpp` читает ввод и показывает результаты, а классы предметной области не зависят от консольного ввода и вывода. Меню формирует каталог из четырёх наследников `Service`. Заказ принимает `const Service&` и вызывает виртуальный метод `quote`. Например, диагностика выбирает длительность по числу неисправностей, а ремонт тормозов учитывает износ колодок и срочность. Метод `recommended` позволяет запрашивать рекомендации через тот же интерфейс.

### Классы

У каждого класса свой заголовочный файл `.h` с объявлением и одноимённый `.cpp` с реализацией. Ссылки в таблице ведут к заголовкам. Файлы сгруппированы в `src` по назначению.

В предметной области **52 класса**, **182 поля**, **133 содержательных метода** и **94 ассоциации**. Класс меню и **13 собственных классов исключений** показаны в той же таблице и учитываются отдельно. При подсчёте методов исключены конструкторы, деструкторы, простые геттеры, поиск по ключу и абстрактные объявления. Ассоциация учитывается один раз для каждой направленной пары классов, связанных полем или параметром метода либо конструктора. Наследование и возвращаемые значения в это число не входят.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
| --- | ---: | ---: | --- |
| [`Customer`](src/vehicle/Customer.h) | 4 | 2 | — |
| [`Car`](src/vehicle/Car.h) | 4 | 2 | — |
| [`Registration`](src/vehicle/Registration.h) | 3 | 2 | Car, Customer |
| [`Oil`](src/vehicle/Oil.h) | 3 | 2 | Car |
| [`Tire`](src/vehicle/Tire.h) | 3 | 2 | — |
| [`Battery`](src/vehicle/Battery.h) | 3 | 2 | — |
| [`Brakes`](src/vehicle/Brakes.h) | 3 | 2 | — |
| [`Inspection`](src/vehicle/Inspection.h) | 3 | 2 | Battery, Brakes, Tire |
| [`ServiceRecord`](src/vehicle/ServiceRecord.h) | 4 | 2 | Car |
| [`History`](src/vehicle/History.h) | 3 | 3 | Car, ServiceRecord |
| [`Slot`](src/schedule/Slot.h) | 3 | 2 | — |
| [`Mechanic`](src/schedule/Mechanic.h) | 4 | 2 | — |
| [`Shift`](src/schedule/Shift.h) | 3 | 2 | Mechanic, Slot |
| [`Lift`](src/schedule/Lift.h) | 3 | 2 | — |
| [`Bay`](src/schedule/Bay.h) | 3 | 2 | Lift |
| [`Tool`](src/schedule/Tool.h) | 4 | 3 | — |
| [`Appointment`](src/schedule/Appointment.h) | 4 | 2 | Car, Slot |
| [`Calendar`](src/schedule/Calendar.h) | 3 | 2 | Appointment |
| [`Training`](src/schedule/Training.h) | 3 | 2 | Mechanic |
| [`Team`](src/schedule/Team.h) | 3 | 2 | Mechanic |
| [`Part`](src/inventory/Part.h) | 4 | 2 | Car |
| [`Bin`](src/inventory/Bin.h) | 4 | 5 | Part |
| [`Supplier`](src/inventory/Supplier.h) | 4 | 2 | — |
| [`SupplyLine`](src/inventory/SupplyLine.h) | 3 | 2 | Part |
| [`Delivery`](src/inventory/Delivery.h) | 4 | 2 | Supplier, SupplyLine |
| [`StockRequest`](src/inventory/StockRequest.h) | 4 | 2 | Car, Part |
| [`Reservation`](src/inventory/Reservation.h) | 2 | 3 | Bin, StockRequest |
| [`StockReturn`](src/inventory/StockReturn.h) | 3 | 2 | Bin, Part |
| [`InventoryAudit`](src/inventory/InventoryAudit.h) | 3 | 2 | Bin |
| [`Warehouse`](src/inventory/Warehouse.h) | 2 | 5 | Bin, Delivery, Reservation, StockRequest |
| [`LaborRate`](src/service/LaborRate.h) | 3 | 2 | — |
| [`JobLine`](src/service/JobLine.h) | 4 | 2 | Mechanic |
| [`Service`](src/service/Service.h) | 0 | 0 | Car, Inspection, LaborRate |
| [`OilChange`](src/service/OilChange.h) | 3 | 2 | Car, Inspection, LaborRate, Oil |
| [`BrakeRepair`](src/service/BrakeRepair.h) | 3 | 2 | Car, Inspection, LaborRate |
| [`Diagnostics`](src/service/Diagnostics.h) | 3 | 2 | Car, Inspection, LaborRate |
| [`TireService`](src/service/TireService.h) | 3 | 2 | Car, Inspection, LaborRate |
| [`Discount`](src/service/Discount.h) | 3 | 2 | — |
| [`Estimate`](src/service/Estimate.h) | 3 | 7 | Discount, JobLine, Mechanic |
| [`DiagnosticReport`](src/service/DiagnosticReport.h) | 3 | 2 | Inspection, Mechanic |
| [`RoadTest`](src/service/RoadTest.h) | 3 | 2 | Car, Inspection |
| [`Payment`](src/billing/Payment.h) | 4 | 2 | — |
| [`Invoice`](src/billing/Invoice.h) | 4 | 4 | Payment |
| [`Warranty`](src/billing/Warranty.h) | 5 | 2 | Car |
| [`WarrantyClaim`](src/billing/WarrantyClaim.h) | 4 | 2 | Car, Warranty |
| [`Expense`](src/billing/Expense.h) | 3 | 2 | — |
| [`CashBook`](src/billing/CashBook.h) | 3 | 3 | Expense, Invoice |
| [`Intake`](src/orders/Intake.h) | 5 | 2 | Bay, Car, Customer, Inspection, Slot |
| [`RepairReport`](src/orders/RepairReport.h) | 4 | 2 | Car, Inspection, Intake, Slot |
| [`WorkOrder`](src/orders/WorkOrder.h) | 7 | 11 | Bay, Calendar, Estimate, Intake, Invoice, LaborRate, RepairReport, Service, ServiceRecord, Shift, Slot, Warehouse |
| [`DayReport`](src/orders/DayReport.h) | 5 | 2 | WorkOrder |
| [`Workshop`](src/orders/Workshop.h) | 8 | 7 | Bay, Calendar, Intake, LaborRate, Mechanic, RepairReport, Slot, Warehouse, WorkOrder |
| [`Console`](src/Console.h) | 3 | 11 | WorkOrder, Workshop |
| [`InputError`](src/errors/InputError.h) | 0 | 0 | — |
| [`MileageError`](src/errors/MileageError.h) | 0 | 0 | — |
| [`BookingError`](src/errors/BookingError.h) | 0 | 0 | — |
| [`SkillError`](src/errors/SkillError.h) | 0 | 0 | — |
| [`EquipmentError`](src/errors/EquipmentError.h) | 0 | 0 | — |
| [`StockError`](src/errors/StockError.h) | 0 | 0 | — |
| [`CompatibilityError`](src/errors/CompatibilityError.h) | 0 | 0 | — |
| [`OrderError`](src/errors/OrderError.h) | 0 | 0 | — |
| [`BudgetError`](src/errors/BudgetError.h) | 0 | 0 | — |
| [`PaymentError`](src/errors/PaymentError.h) | 0 | 0 | — |
| [`WarrantyError`](src/errors/WarrantyError.h) | 0 | 0 | — |
| [`SafetyError`](src/errors/SafetyError.h) | 0 | 0 | — |
| [`CustomerError`](src/errors/CustomerError.h) | 0 | 0 | — |

### Поля и методы предметной области

<details>
<summary>Автомобиль и клиент</summary>

- `Customer`. Поля — имя `name`, телефон `phone`, бюджет `limit`, согласие `consent`. `validate` проверяет анкету. `approve` проверяет согласие и лимит.
- `Car`. Поля — номер `plate`, модель `model`, год `year`, пробег `km`. `driveTo` обновляет пробег без уменьшения. `age` считает возраст.
- `Registration`. Поля — владелец `owner`, машина `car`, срок `expires`. `valid` проверяет срок и номер. `transfer` меняет владельца после проверки.
- `Oil`. Поля — пробег последней замены `changed`, интервал `interval`, объём `litres`. `due` проверяет срок замены. `replace` сверяет объём и отмечает замену.
- `Tire`. Поля — давление `pressure`, норма `target`, протектор `tread`. `safe` проверяет давление и протектор. `inflate` доводит давление до нормы.
- `Battery`. Поля — заряд `charge`, ёмкость `capacity`, возраст `years`. `weak` выявляет слабую батарею. `recharge` возвращает количество добавленного заряда.
- `Brakes`. Поля — передние `front` и задние `rear` колодки, минимальная толщина `minimum`. `worn` выявляет износ. `replacePads` устанавливает толщину новых колодок.
- `Inspection`. Поля — шина `tire`, батарея `battery`, тормоза `brakes`. `faults` считает отклонения. `allowTrip` проверяет допуск к поездке.
- `ServiceRecord`. Поля — машина `car`, день `day`, цена `cost`, работа `operation`. `matches` сверяет номер машины. `since` считает пробег с обслуживания.
- `History`. Поля — машина `car`, записи `records`, интервал `interval`. `record` проверяет и добавляет запись. `spent` суммирует расходы. `overdue` проверяет срок ТО.

</details>

<details>
<summary>Расписание и персонал</summary>

- `Slot`. Поля — день `day`, начало `start`, конец `end`. `validate` проверяет границы интервала. `overlaps` выявляет пересечение.
- `Mechanic`. Поля — имя `name`, разряд `grade`, ставка `rate`, часы `hours`. `assign` проверяет разряд и нагрузку. `pay` начисляет оплату по часам.
- `Shift`. Поля — механик `worker`, интервал `slot`, час обеда `breakHour`. `covers` проверяет, помещается ли заказ в смену. `remaining` считает свободные часы.
- `Lift`. Поля — грузоподъёмность `capacity`, осмотр `lastCheck`, период `interval`. `ready` проверяет массу и срок осмотра. `inspect` обновляет день проверки.
- `Bay`. Поля — номер `number`, подъёмник `lift`, занятость `busy`. `occupy` занимает исправный пост. `freeBay` освобождает его.
- `Tool`. Поля — название `name`, циклы `uses`, ресурс `serviceAfter`, выдача `taken`. `borrow` выдаёт исправный инструмент. `giveBack` отмечает возврат и износ. `maintain` сбрасывает счётчик ресурса.
- `Appointment`. Поля — машина `car`, интервал `slot`, пост `bay`, отмена `cancelled`. `conflicts` ищет конфликт по посту или машине. `cancel` проверяет срок отмены.
- `Calendar`. Поля — открытие `opens`, закрытие `closes`, записи `visits`. `book` проверяет часы работы и пересечения. `load` суммирует занятые часы.
- `Training`. Поля — тема `topic`, разряд `level`, цена `fee`. `eligible` сверяет текущий разряд. `certify` проверяет бюджет и повышает разряд.
- `Team`. Поля — старший `lead`, помощник `helper`, премия `bonus`. `payroll` рассчитывает зарплату бригады. `distribute` делит часы с учётом квалификации.

</details>

<details>
<summary>Склад</summary>

- `Part`. Поля — артикул `sku`, название `name`, модель `model`, цена `price`. `validate` проверяет карточку детали. `checkFit` проверяет совместимость.
- `Bin`. Поля — деталь `part`, остаток `onHand`, резерв `reserved`, минимум `minimum`. `receive` принимает детали. `hold` резервирует запас. `release` снимает резерв. `use` списывает детали. `needsMore` проверяет необходимость пополнения.
- `Supplier`. Поля — имя `name`, телефон `phone`, срок `leadDays`, минимум `minimumOrder`. `arrivalDay` рассчитывает день поставки. `accept` проверяет сумму заказа.
- `SupplyLine`. Поля — деталь `part`, количество `quantity`, закупочная цена `unitCost`. `total` проверяет параметры и считает сумму. `setQuantity` меняет объём в допустимых пределах.
- `Delivery`. Поля — поставщик `supplier`, позиция `line`, день заказа `orderedDay`, день приёмки `arrivedDay`. `late` определяет опоздание. `validate` проверяет дату и условия поставщика.
- `StockRequest`. Поля — машина `car`, артикул `sku`, заказ `order`, количество `quantity`. `estimate` проверяет совместимость и считает цену. `sameItem` сверяет позицию заказа.
- `Reservation`. Поля — заявка `request`, статус `state`. `check` проверяет активный резерв. `cancel` возвращает резерв. `consume` списывает его.
- `StockReturn`. Поля — деталь `part`, количество `quantity`, причина `reason`. `putBack` возвращает детали в ячейку. `credit` считает сумму возврата.
- `InventoryAudit`. Поля — артикул `sku`, фактический остаток `counted`, день сверки `day`. `discrepancy` считает расхождение с учётом резерва. `reconcile` обновляет остаток.
- `Warehouse`. Поля — ячейки `bins`, резервы `reservations`. `add` добавляет уникальный артикул. `find` ищет ячейку. `receive` принимает поставку. `reserve` резервирует детали. `close` списывает или возвращает резервы заказа. `reorderList` составляет список пополнения.

</details>

<details>
<summary>Услуги и смета</summary>

- `LaborRate`. Поля — обычная `standard` и повышенная `advanced` ставки, надбавка `emergencyPercent`. `charge` считает стоимость часов. `emergencyCharge` добавляет надбавку.
- `JobLine`. Поля — описание `description`, цена труда `labor`, часы `hours`, разряд `grade`. `validate` проверяет строку сметы. `assign` назначает работу механику.
- `Service`. Собственных полей нет. Виртуальный интерфейс `quote` для расчёта и `recommended` для рекомендации.
- `OilChange`. Поля — параметры масла `oil`, часы `hours`, сорт `oilType`. `quote` считает замену по обычной ставке. `recommended` проверяет интервал.
- `BrakeRepair`. Поля — базовые `baseHours` и дополнительные `extraHours` часы, срочность `urgent`. `quote` учитывает износ и срочность. `recommended` выявляет необходимость ремонта.
- `Diagnostics`. Поля — обычное `baseHours` и расширенное `complexHours` время, порог `threshold`. `quote` выбирает объём диагностики. `recommended` проверяет наличие неисправностей.
- `TireService`. Поля — колёса `wheels`, производительность `hourlyWheels`, сезон `season`. `quote` округляет длительность вверх. `recommended` оценивает состояние шины.
- `Discount`. Поля — процент `percent`, порог `minimum`, предел скидки `maximum`. `applies` проверяет порог. `deduction` вычисляет вычет с ограничением.
- `Estimate`. Поля — работы `jobs`, сумма деталей `parts`, скидка `discount`. `add` и `addParts` добавляют позиции в допустимых пределах. `apply` применяет скидку. `hours`, `labor` и `total` считают время, труд и итог. `assign` назначает работы целиком после проверки.
- `DiagnosticReport`. Поля — осмотр `inspection`, механик `mechanic`, день `day`. `requiresAttention` выявляет неисправности после проверки разряда. `clearForDelivery` проверяет допуск к выдаче.
- `RoadTest`. Поля — машина `car`, осмотр `inspection`, расстояние `distance`. `perform` проверяет безопасность и добавляет пробег. `confirm` сверяет результат поездки.

</details>

<details>
<summary>Оплата и гарантия</summary>

- `Payment`. Поля — заказ `order`, сумма `amount`, дата `day`, способ `method`. `validate` сверяет платёж со счётом. `onDay` отбирает платежи по дню и способу.
- `Invoice`. Поля — заказ `order`, сумма `amount`, день выставления `openedDay`, платежи `payments`. `pay` принимает частичные платежи. `balance` считает остаток. `received` суммирует платежи по дню и способу. `settlementDay` подтверждает полную оплату.
- `Warranty`. Поля — машина `car`, заказ `order`, начало `issued`, сроки `days` и `distance`. `covers` проверяет автомобиль, дату и пробег. `remaining` считает оставшиеся дни.
- `WarrantyClaim`. Поля — гарантия `warranty`, текущие данные `current`, день `day`, жалоба `complaint`. `approve` проверяет обращение. `remaining` возвращает остаток после проверки.
- `Expense`. Поля — сумма `amount`, день `day`, причина `reason`. `validate` проверяет расход. `onDay` отбирает расходы по дате.
- `CashBook`. Поля — счета `invoices`, расходы `expenses`, остаток на открытии `openingCash`. `record` добавляет расход. `income` подсчитывает платежи. `cashAtClose` рассчитывает остаток наличных.

</details>

<details>
<summary>Заказ-наряд</summary>

- `Intake`. Поля — клиент `customer`, машина `car`, осмотр `inspection`, масса `weight`, жалоба `complaint`. `validate` проверяет данные приёмки. `visit` формирует запись на пост.
- `RepairReport`. Поля — итоговый осмотр `inspection`, пробег `mileage`, день `day`, описание `notes`. `validate` проверяет безопасность, дату и пробег. `record` формирует запись обслуживания.
- `WorkOrder`. Поля — номер `id`, приёмка `intake`, запись `slot`, смета `estimate`, статус `state`, счёт `invoice`, история работ `serviceRecord`. `expect` проверяет этап. `quote` добавляет услугу. `requestPart` резервирует деталь. `approve` согласует смету. `start` занимает пост. `finish` принимает отчёт и выставляет счёт. `pay` принимает оплату. `release` выдаёт автомобиль с гарантией. `cancel` освобождает запись и запчасти. `balance` показывает актуальный остаток. `completedOn` отбирает завершённые работы. `number`, `status`, `car`, `booking`, `total`, `billing` дают сведения о заказе.
- `DayReport`. Поля — день `day`, часы записи `bookedHours`, завершённые заказы `completed`, наличные `cash`, карта `card`. `summarize` учитывает оплату и завершение заказа. `income` объединяет платежи.
- `Workshop`. Поля — заказы `orders`, следующий номер `nextId`, календарь `calendar`, пост `bay`, мастер `mechanic`, обед `breakHour`, склад `stock`, тариф `rate`. `book` регистрирует заказ. `find` ищет его по номеру. `start`, `finish`, `cancel` координируют заказ, склад и пост. `maintainLift` управляет осмотром свободного подъёмника. `report` строит отчёт. `ordersFor` находит заказы машины.

</details>

### Меню

`Console` хранит потоки `input` и `output` и объект мастерской `shop`. Методы `line`, `number` и `inspect` читают и проверяют ввод. Методы `book`, `quote`, `reserve`, `finish`, `pay` и `report` обслуживают пункты меню. Метод `execute` выбирает действие, а `run` выводит меню и обрабатывает ошибки.

Перечисления `OrderState`, `PaymentMethod` и `ReservationState` задают этапы заказа, способы оплаты и состояния резерва.

### Исключения

Каждый класс наследует `std::runtime_error`. Конструктор задаёт сообщение для своей ошибки.

- `InputError`. Формат или допустимый диапазон данных нарушен.
- `MileageError`. Указанный пробег меньше предыдущего.
- `BookingError`. Время занято, запись выходит за пределы смены или отменяется слишком поздно.
- `SkillError`. Квалификация механика не подходит для работы или обучения.
- `EquipmentError`. Пост или инструмент занят, просрочен осмотр или превышена грузоподъёмность.
- `StockError`. Нет артикула, доступного запаса или действующего резерва.
- `CompatibilityError`. Деталь не подходит к модели автомобиля.
- `OrderError`. Заказ отсутствует или действие недоступно на текущем этапе.
- `BudgetError`. Стоимость превышает согласованный бюджет.
- `PaymentError`. Платёж некорректен или на счёте остался долг перед выдачей.
- `WarrantyError`. Обращение не соответствует условиям гарантии.
- `SafetyError`. Осмотр выявил препятствие для поездки или выдачи.
- `CustomerError`. Клиент не дал согласия на ремонт.

## Проверки в GitHub Actions

Workflow `Lab 2 - Workshop` собирает приложение и тесты, проверяет покрытие строк модели и меню выше 90% и запускает Cppcheck.

Все тесты находятся в `tests/tests.cpp`. Они используют Catch2 v2 из существующего
`lab1/task1/game/game/catch.hpp`. CTest запускает семь сценариев по тегам Catch2. Меню
проверяется через входной и выходной потоки. Файл `src/main.cpp` исключён из покрытия.

Результаты тестов, таблицу покрытия и вывод Cppcheck можно открыть в логах задания
**Tests, coverage, and static analysis**. Внизу страницы запуска в разделе **Artifacts**
доступен архив `coverage-lab2`. Распакуйте его и откройте `index.html`, чтобы увидеть
покрытие по файлам и перейти к отмеченным строкам кода.

Сборка Windows архивирует исполняемый файл со статической средой выполнения MSVC и проверяет запуск из распакованного архива. При отправке тега `lab2-v*` архив публикуется в GitHub Releases после прохождения обоих заданий.

## Отчёт покрытия из консоли

В Windows с установленным OpenCppCoverage соберите цель `coverage` из PowerShell
в папке `lab2`. Она запустит тесты и откроет HTML-отчёт с диаграммами в браузере.

```powershell
cmake --build build --config Debug --target coverage
```

Если папка `build` ещё не настроена, один раз выполните `cmake -S . -B build`.
Отчёт сохраняется в `build/coverage_report/index.html`.

В Linux или WSL с GCC, CMake и установленным `gcovr` выполните команды из папки `lab2`.

```sh
cmake -S . -B build/coverage-build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="--coverage -O0 -g"
cmake --build build/coverage-build --parallel
ctest --test-dir build/coverage-build --output-on-failure --no-tests=error
mkdir -p build/coverage
gcovr --root . --filter 'src/' --exclude 'src/main\.cpp$' \
  --txt --html-details build/coverage/index.html build/coverage-build
```

`ctest` выводит результат тестов, а `gcovr` печатает таблицу покрытия и сохраняет
подробный HTML в `build/coverage/index.html`.
