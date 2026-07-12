const express = require('express');
const axios = require('axios');
const NodeCache = require('node-cache');

const app = express();
const cache = new NodeCache({ stdTTL: 3600 });

const PORT = process.env.PORT || 3000;
const USE_MOCK = process.env.USE_MOCK === 'true';

const mockPOIData = [
    { id: '1', name: '重庆小面', address: '软件园一期A座', distance: 580, price: 28, rating: 4.5, category: '川菜', tags: ['面食', '快餐', '辣'], location: { lat: 30.5728, lng: 104.0668 } },
    { id: '2', name: '麦当劳', address: '软件园一期B座', distance: 320, price: 35, rating: 4.2, category: '西餐', tags: ['快餐', '汉堡'], location: { lat: 30.5730, lng: 104.0670 } },
    { id: '3', name: '海底捞', address: '天府三街', distance: 1200, price: 120, rating: 4.9, category: '火锅', tags: ['火锅', '服务好'], location: { lat: 30.5750, lng: 104.0680 } },
    { id: '4', name: '黄焖鸡米饭', address: '软件园二期', distance: 300, price: 25, rating: 3.5, category: '家常菜', tags: ['快餐', '鸡肉'], location: { lat: 30.5725, lng: 104.0665 } },
    { id: '5', name: '真功夫', address: '软件园一期C座', distance: 450, price: 30, rating: 4.0, category: '快餐', tags: ['快餐', '蒸菜'], location: { lat: 30.5732, lng: 104.0672 } },
    { id: '6', name: '星巴克', address: '软件园一期D座', distance: 600, price: 45, rating: 4.6, category: '饮品', tags: ['咖啡', '下午茶'], location: { lat: 30.5735, lng: 104.0675 } },
    { id: '7', name: '老北京炸酱面', address: '天府二街', distance: 800, price: 22, rating: 4.3, category: '面食', tags: ['面食', '北京'], location: { lat: 30.5740, lng: 104.0678 } },
    { id: '8', name: '川人川味', address: '软件园三期', distance: 950, price: 55, rating: 4.4, category: '川菜', tags: ['川菜', '聚餐'], location: { lat: 30.5745, lng: 104.0685 } },
    { id: '9', name: '兰州拉面', address: '软件园一期E座', distance: 280, price: 18, rating: 4.1, category: '面食', tags: ['面食', '清真'], location: { lat: 30.5722, lng: 104.0662 } },
    { id: '10', name: '杨国福麻辣烫', address: '天府四街', distance: 1100, price: 35, rating: 4.0, category: '麻辣烫', tags: ['麻辣烫', '自选'], location: { lat: 30.5755, lng: 104.0690 } },
    { id: '11', name: '肯德基', address: '软件园一期F座', distance: 520, price: 38, rating: 4.1, category: '西餐', tags: ['快餐', '炸鸡'], location: { lat: 30.5728, lng: 104.0668 } },
    { id: '12', name: '喜茶', address: '软件园二期G座', distance: 700, price: 22, rating: 4.7, category: '饮品', tags: ['奶茶', '网红'], location: { lat: 30.5738, lng: 104.0676 } },
    { id: '13', name: '潮汕牛肉火锅', address: '天府五街', distance: 1500, price: 150, rating: 4.8, category: '火锅', tags: ['火锅', '牛肉'], location: { lat: 30.5760, lng: 104.0700 } },
    { id: '14', name: '沙县小吃', address: '软件园一期H座', distance: 180, price: 15, rating: 3.8, category: '快餐', tags: ['快餐', '实惠'], location: { lat: 30.5720, lng: 104.0660 } },
    { id: '15', name: '广州肠粉', address: '软件园二期I座', distance: 650, price: 20, rating: 4.2, category: '粤菜', tags: ['粤菜', '早餐'], location: { lat: 30.5736, lng: 104.0674 } },
    { id: '16', name: '云南过桥米线', address: '天府六街', distance: 1800, price: 32, rating: 4.3, category: '米线', tags: ['米线', '云南'], location: { lat: 30.5770, lng: 104.0710 } },
    { id: '17', name: '东北饺子', address: '软件园一期J座', distance: 400, price: 30, rating: 4.0, category: '东北菜', tags: ['饺子', '东北'], location: { lat: 30.5726, lng: 104.0666 } },
    { id: '18', name: '寿司店', address: '天府三街K座', distance: 1300, price: 80, rating: 4.5, category: '日料', tags: ['寿司', '日料'], location: { lat: 30.5752, lng: 104.0688 } },
    { id: '19', name: '比萨店', address: '软件园二期L座', distance: 850, price: 65, rating: 4.2, category: '西餐', tags: ['比萨', '西餐'], location: { lat: 30.5742, lng: 104.0682 } },
    { id: '20', name: '湘菜馆', address: '天府四街M座', distance: 1400, price: 60, rating: 4.4, category: '湘菜', tags: ['湘菜', '辣'], location: { lat: 30.5758, lng: 104.0695 } }
];

async function fetchFromMeituan(lat, lng) {
    try {
        const response = await axios.get('https://m.meituan.com/gateway/poi/search', {
            params: {
                lat,
                lng,
                category: '美食',
                limit: 50
            },
            headers: {
                'User-Agent': 'Mozilla/5.0 (iPhone; CPU iPhone OS 16)',
                'Referer': 'https://m.meituan.com/'
            },
            timeout: 5000
        });
        return cleanPOIData(response.data);
    } catch (error) {
        console.warn('Meituan API failed, returning mock data:', error.message);
        return mockPOIData;
    }
}

function cleanPOIData(rawData) {
    if (!rawData || !Array.isArray(rawData)) {
        return mockPOIData;
    }
    return rawData.map(item => ({
        id: item.id || item.poiId,
        name: item.name || '未知餐厅',
        address: item.address || '',
        distance: item.distance || 0,
        price: item.price || 0,
        rating: item.rating || 0,
        category: item.category || '美食',
        tags: item.tags || [],
        location: {
            lat: item.lat || item.location?.lat || 30.5728,
            lng: item.lng || item.location?.lng || 104.0668
        }
    }));
}

app.get('/api/poi', async (req, res) => {
    const { lat, lng, limit = 50 } = req.query;
    
    if (!lat || !lng) {
        return res.json({
            code: 1001,
            message: 'Missing lat or lng parameter',
            data: []
        });
    }

    const cacheKey = `poi_${lat}_${lng}_${limit}`;
    const cached = cache.get(cacheKey);
    
    if (cached) {
        console.log(`Cache hit for ${cacheKey}`);
        return res.json({ code: 0, message: 'success', data: cached.slice(0, parseInt(limit)) });
    }

    console.log(`Fetching POI data for lat=${lat}, lng=${lng}`);
    
    let data;
    if (USE_MOCK) {
        data = mockPOIData;
    } else {
        data = await fetchFromMeituan(lat, lng);
    }

    cache.set(cacheKey, data);
    res.json({
        code: 0,
        message: 'success',
        data: data.slice(0, parseInt(limit))
    });
});

app.get('/api/health', (req, res) => {
    res.json({
        code: 0,
        message: 'success',
        data: {
            status: 'healthy',
            timestamp: Date.now(),
            useMock: USE_MOCK
        }
    });
});

app.listen(PORT, () => {
    console.log(`EatDecider Provider running on http://localhost:${PORT}`);
    console.log(`Mock mode: ${USE_MOCK ? 'enabled' : 'disabled'}`);
});