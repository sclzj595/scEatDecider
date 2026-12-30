import { ref, onMounted } from 'vue'

export function useLocation() {
  const location = ref<{ lat: number; lng: number } | null>(null)
  const locationName = ref('')
  const isLoading = ref(false)
  const error = ref<string | null>(null)

  const getLocation = async () => {
    isLoading.value = true
    error.value = null

    try {
      if ('geolocation' in navigator) {
        const position = await new Promise<GeolocationPosition>((resolve, reject) => {
          navigator.geolocation.getCurrentPosition(resolve, reject, {
            enableHighAccuracy: true,
            timeout: 10000,
            maximumAge: 60000
          })
        })

        location.value = {
          lat: position.coords.latitude,
          lng: position.coords.longitude
        }

        await fetchLocationName(position.coords.latitude, position.coords.longitude)
      } else {
        error.value = '浏览器不支持定位'
        location.value = { lat: 30.5728, lng: 104.0668 }
      }
    } catch (e) {
      error.value = '获取位置失败，使用默认位置'
      location.value = { lat: 30.5728, lng: 104.0668 }
    } finally {
      isLoading.value = false
    }
  }

  const fetchLocationName = async (lat: number, lng: number) => {
    try {
      const response = await fetch(
        `https://api.map.baidu.com/reverse_geocoding/v3/?ak=YOUR_BAIDU_MAP_KEY&output=json&coordtype=wgs84ll&location=${lat},${lng}`
      )
      const data = await response.json()
      if (data.status === 0) {
        locationName.value = data.result.addressComponent.city || data.result.formatted_address
      }
    } catch (e) {
      console.error('获取位置名称失败:', e)
    }
  }

  onMounted(() => {
    getLocation()
  })

  return {
    location,
    locationName,
    isLoading,
    error,
    getLocation
  }
}