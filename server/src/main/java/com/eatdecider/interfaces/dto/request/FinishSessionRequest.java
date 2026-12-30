package com.eatdecider.interfaces.dto.request;

import javax.validation.constraints.NotBlank;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

@Data
@NoArgsConstructor
@AllArgsConstructor
public class FinishSessionRequest {
    @NotBlank(message = "POI ID不能为空")
    private String id;
    private String poiId;
    
    public String getId() {
        return id != null ? id : poiId;
    }
}