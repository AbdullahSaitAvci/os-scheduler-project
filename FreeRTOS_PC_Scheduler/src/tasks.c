#include "FreeRTOS.h"
#include "task.h"

// Genel job task fonksiyonu
// Scheduler tarafindan suspend/resume/delete edilir
// Isin bitmesi durumu gercek bir is verilmemis olmasi ve simulasyon yaptigimizdan oturu
// Gercege aykiri sekilde scheduler tarafindan kontrol edilmekte, sabit bir sure verilmektedir
// Odev dokumaninda kendi kendine suspend durumu dahil ciktilari basmasi istenmesine ragmen
// Suspend edilen taska ait bunu gerceklestirecek bir callback yapisi bulunmamaktadir
// Zaten mantikli ve normal olan da zamani yoneten yapinin (cizelgeleyici, main thread, main task vs.)
// Bunu kontrol etmesi ve bilmesi olacaktir
void vJobTask(void* pvParameters) {
    while (1) {
        // Scheduler bizi durdurana kadar calisiyor "is yapiyoruz"
        // Gereksiz yere CPU'yu yormamak icin 100ms beklemeler kondu
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
