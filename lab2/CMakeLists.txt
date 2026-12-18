cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0091 NEW)
project(Workshop LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  add_compile_options(/utf-8 /W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()
add_library(WorkshopModel
  src/billing/CashBook.cpp
  src/billing/Expense.cpp
  src/billing/Invoice.cpp
  src/billing/Payment.cpp
  src/billing/Warranty.cpp
  src/billing/WarrantyClaim.cpp
  src/errors/BookingError.cpp
  src/errors/BudgetError.cpp
  src/errors/CompatibilityError.cpp
  src/errors/CustomerError.cpp
  src/errors/EquipmentError.cpp
  src/errors/InputError.cpp
  src/errors/MileageError.cpp
  src/errors/OrderError.cpp
  src/errors/PaymentError.cpp
  src/errors/Require.cpp
  src/errors/SafetyError.cpp
  src/errors/SkillError.cpp
  src/errors/StockError.cpp
  src/errors/WarrantyError.cpp
  src/inventory/Bin.cpp
  src/inventory/Delivery.cpp
  src/inventory/InventoryAudit.cpp
  src/inventory/Part.cpp
  src/inventory/Reservation.cpp
  src/inventory/StockRequest.cpp
  src/inventory/StockReturn.cpp
  src/inventory/Supplier.cpp
  src/inventory/SupplyLine.cpp
  src/inventory/Warehouse.cpp
  src/orders/DayReport.cpp
  src/orders/Intake.cpp
  src/orders/RepairReport.cpp
  src/orders/WorkOrder.cpp
  src/orders/Workshop.cpp
  src/schedule/Appointment.cpp
  src/schedule/Bay.cpp
  src/schedule/Calendar.cpp
  src/schedule/Lift.cpp
  src/schedule/Mechanic.cpp
  src/schedule/Shift.cpp
  src/schedule/Slot.cpp
  src/schedule/Team.cpp
  src/schedule/Tool.cpp
  src/schedule/Training.cpp
  src/service/BrakeRepair.cpp
  src/service/DiagnosticReport.cpp
  src/service/Diagnostics.cpp
  src/service/Discount.cpp
  src/service/Estimate.cpp
  src/service/JobLine.cpp
  src/service/LaborRate.cpp
  src/service/OilChange.cpp
  src/service/RoadTest.cpp
  src/service/Service.cpp
  src/service/TireService.cpp
  src/vehicle/Battery.cpp
  src/vehicle/Brakes.cpp
  src/vehicle/Car.cpp
  src/vehicle/Customer.cpp
  src/vehicle/History.cpp
  src/vehicle/Inspection.cpp
  src/vehicle/Oil.cpp
  src/vehicle/Registration.cpp
  src/vehicle/ServiceRecord.cpp
  src/vehicle/Tire.cpp
)
target_include_directories(WorkshopModel PUBLIC src)

add_library(WorkshopMenu src/Console.cpp)
target_link_libraries(WorkshopMenu PUBLIC WorkshopModel)
add_executable(Workshop src/main.cpp)
target_link_libraries(Workshop PRIVATE WorkshopMenu)

enable_testing()
add_executable(WorkshopTests tests/tests.cpp)
target_link_libraries(WorkshopTests PRIVATE WorkshopMenu)
target_include_directories(WorkshopTests SYSTEM PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/../lab1/task1/game/game")
foreach(suite IN ITEMS vehicle schedule inventory service billing workshop console)
  add_test(NAME workshop.${suite} COMMAND WorkshopTests "[${suite}]" --warn NoTests)
endforeach()

if(WIN32)
  find_program(OPENCPPCOVERAGE_EXE OpenCppCoverage)
  if(OPENCPPCOVERAGE_EXE)
    file(TO_NATIVE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src" COVERAGE_SOURCES)
    file(TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/coverage_report" COVERAGE_REPORT_DIR)

    add_custom_target(coverage
      COMMAND "${OPENCPPCOVERAGE_EXE}"
        "--sources=${COVERAGE_SOURCES}"
        "--excluded_sources=*main.cpp"
        "--export_type=html:${COVERAGE_REPORT_DIR}"
        -- "$<TARGET_FILE:WorkshopTests>" --warn NoTests
      COMMAND cmd.exe /c start "" "${COVERAGE_REPORT_DIR}\\index.html"
      DEPENDS WorkshopTests
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
      COMMENT "Running WorkshopTests and opening the HTML coverage report"
      VERBATIM
    )
  else()
    message(STATUS "OpenCppCoverage not found. Install it to enable the coverage target.")
  endif()
endif()
